#!/usr/bin/env python3
"""Прогоняет GLSL ES программы рендера (src/graphics/rhi/shaders/generated) через Mali
Offline Compiler и показывает, во что они обходятся мобильному GPU. Описание и правила
чтения результата - в README.md рядом."""

import argparse
import concurrent.futures
import glob
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile

TOOL_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_DIR = os.path.dirname(os.path.dirname(TOOL_DIR))
SHADER_DIR = os.path.join(REPO_DIR, 'src', 'graphics', 'rhi', 'shaders', 'generated')
DEFAULT_VARIANTS = os.path.join(TOOL_DIR, 'variants.txt')

# Стадии программ - зеркало GetShaderSourceGL (ShadersGL.cpp)
PROGRAMS = {
    'Frame': ('frame_vs', 'frame_ps'),
    'FrameSharp': ('frame_vs', 'frame_sharp_ps'),
    'Sprite2D': ('quad2d_vs', 'sprite2d_ps'),
    'Color2D': ('quad2d_vs', 'color2d_ps'),
    'Line2D': ('quad2d_vs', 'line2d_ps'),
    'Capture2D': ('quad2d_vs', 'capture2d_ps'),
    # Пиксельная стадия сцены: варианты по константам специализации
    'Scene3D': (None, 'scene_variant_ps'),
    'Scene3DColor': ('scene_color_vs', 'scene_variant_ps'),
    'Scene3DMesh': ('scene_mesh_vs', 'scene_variant_ps'),
    'Scene3DMeshColor': ('scene_mesh_color_vs', 'scene_variant_ps'),
    'Scene3DMeshAnimated': ('scene_mesh_anim_vs', 'scene_variant_ps'),
    'Scene3DMeshColorAnimated': ('scene_mesh_color_anim_vs', 'scene_variant_ps'),
}

# Константы специализации варианта Scene3D по номерам - зеркало SceneShaderDefines (SceneShaderKey.cpp).
STAGE_FIELDS = ['COLOR_OP', 'COLOR_ARG1', 'COLOR_ARG2', 'ALPHA_OP', 'ALPHA_ARG1', 'ALPHA_ARG2', 'UV', 'TEX']
SCENE_DEFINES = ['STAGES', 'ALPHA_TEST', 'FOG', 'SPECULAR'] + ['S%d_%s' % (s, f) for s in range(4) for f in STAGE_FIELDS]
OP_NAMES = {0: 'cur', 2: 'sel1', 3: 'sel2', 4: 'mod', 5: 'mod2x', 7: 'add', 13: 'blendT', 14: 'blendF', 16: 'blendC', 22: 'bump'}
ARG_NAMES = {0: 'dif', 1: 'cur', 2: 'tex', 3: 'tf'}
ONE_ARG = {2: 0, 3: 1}

# Шейдерное ядро Bifrost держит полное число потоков, пока шейдеру хватает 32 рабочих
# регистров; ровно 32 на старых драйверах уже медленный режим.
REGISTER_LIMIT = 32
CYCLE_REGRESSION_RATIO = 1.05
CYCLE_REGRESSION_MIN = 0.05


def read_text(path):
    with open(path, encoding='utf-8') as f:
        return f.read()


def shader_file(name):
    return read_text(os.path.join(SHADER_DIR, name + '.es300.glsl'))


def parse_variant(text):
    """'STAGES=1 S0_COLOR_OP=4 ...' -> словарь всех дефайнов; пропущенные равны нулю."""
    values = dict.fromkeys(SCENE_DEFINES, 0)
    for item in text.split():
        if '=' not in item:
            raise ValueError('bad define "%s"' % item)
        name, value = item.split('=', 1)
        if name not in values:
            raise ValueError('unknown define "%s"' % name)
        values[name] = int(value)
    return values


def canonical(values):
    parts = ['STAGES=%d' % values['STAGES']]
    parts += ['%s=%d' % (n, values[n]) for n in SCENE_DEFINES[1:] if values[n]]
    return ' '.join(parts)


def stage_label(values, s):
    def combine(op_key, a1_key, a2_key):
        op = values[op_key]
        name = OP_NAMES.get(op, str(op))
        if op in (0, 22):
            return name
        args = [ARG_NAMES[values[a1_key]], ARG_NAMES[values[a2_key]]]
        if op in ONE_ARG:
            args = [args[ONE_ARG[op]]]
        return '%s(%s)' % (name, ','.join(args))

    p = 'S%d_' % s
    color = combine(p + 'COLOR_OP', p + 'COLOR_ARG1', p + 'COLOR_ARG2')
    alpha = combine(p + 'ALPHA_OP', p + 'ALPHA_ARG1', p + 'ALPHA_ARG2')
    tex = {0: '', 1: ' t%d' % values[p + 'UV'], 2: ' t%d key' % values[p + 'UV']}[values[p + 'TEX']]
    return '%s/%s%s' % (color, alpha, tex)


def variant_label(values):
    flags = [name for key, name in (('ALPHA_TEST', 'atest'), ('FOG', 'fog'), ('SPECULAR', 'spec')) if values[key]]
    stages = [stage_label(values, s) for s in range(values['STAGES'])] or ['diffuse']
    return ' | '.join(stages) + ('  [%s]' % ' '.join(flags) if flags else '')


def read_variants(path):
    """Строки списка вариантов: формат журнала игры "ИМЯ=значение ...", # - комментарий."""
    result = []
    for number, line in enumerate(read_text(path).splitlines(), 1):
        line = line.split('#', 1)[0].strip()
        if not line:
            continue
        # Строка журнала игры целиком: всё до первого "ИМЯ=" отбрасывается
        start = line.find('STAGES=')
        if start < 0:
            continue
        try:
            result.append(parse_variant(line[start:]))
        except ValueError as error:
            print('%s:%d: %s' % (path, number, error), file=sys.stderr)
    return result


class Job:
    def __init__(self, program, kind, label, key, defines):
        self.program = program
        self.kind = kind
        self.label = label
        self.key = key
        self.defines = defines


def build_source(program, kind, defines):
    """Как DeviceGL::CompileStage: константы специализации - дефайнами сразу после #version."""
    vertex, fragment = PROGRAMS[program]
    # Сборка с discard - только под цветовой ключ или альфа-тест (SceneUsesDiscard)
    if program == 'Scene3D' and (defines.get('ALPHA_TEST') or any(defines.get('S%d_TEX' % s) == 2 for s in range(defines.get('STAGES', 0)))):
        fragment = 'scene_variant_discard_ps'
    first, rest = shader_file(vertex if kind == 'vertex' else fragment).split('\n', 1)
    values = ''.join('#define SPIRV_CROSS_CONSTANT_ID_%d %d\n' % (SCENE_DEFINES.index(n), v) for n, v in defines.items())
    return first + '\n' + values + rest


def find_malioc():
    candidates = [os.environ.get('MALIOC'), shutil.which('malioc')]
    candidates += sorted(glob.glob('C:/Program Files/Arm/Arm Performance Studio */mali_offline_compiler/malioc.exe'), reverse=True)
    candidates += sorted(glob.glob('/Applications/Arm_Performance_Studio_*/mali_offline_compiler/malioc'), reverse=True)
    candidates += sorted(glob.glob(os.path.expanduser('~/Arm_Performance_Studio_*/mali_offline_compiler/malioc')), reverse=True)
    for path in candidates:
        if path and os.path.isfile(path):
            return path
    return None


def run_malioc(malioc, core, kind, source, work_dir):
    digest = hashlib.sha1((kind + source).encode('utf-8')).hexdigest()
    path = os.path.join(work_dir, digest + ('.frag' if kind == 'fragment' else '.vert'))
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(source)

    result = subprocess.run([malioc, '-c', core, '--' + kind, '--format', 'json', path], capture_output=True, text=True)
    try:
        shader = json.loads(result.stdout)['shaders'][0]
    except (ValueError, KeyError, IndexError):
        return {'error': (result.stderr or result.stdout).strip()[:300] or 'malioc returned no data'}
    if shader.get('errors'):
        return {'error': '; '.join(shader['errors'][:3])}

    def props(items):
        return {p['name']: p['value'] for p in items}

    flags = props(shader.get('properties', []))
    registers, occupancy, spill, fp16 = 0, 100, False, None
    longest, shortest = [0.0] * 4, [0.0] * 4
    for variant in shader['variants']:
        values = props(variant['properties'])
        registers = max(registers, values.get('work_registers_used', 0))
        occupancy = min(occupancy, values.get('thread_occupancy', 100))
        spill = spill or values.get('has_stack_spilling', False)
        fp16 = values.get('fp16_arithmetic', fp16)
        perf = variant['performance']
        order = perf['pipelines']
        for target, source_key in ((longest, 'longest_path_cycles'), (shortest, 'shortest_path_cycles')):
            cycles = perf[source_key]['cycle_count']
            for pipeline, value in zip(order, cycles):
                if pipeline in ('arithmetic', 'load_store', 'varying', 'texture'):
                    index = ['arithmetic', 'load_store', 'varying', 'texture'].index(pipeline)
                    target[index] += value or 0.0

    return {
        'kind': kind,
        'reg': registers,
        'occupancy': occupancy,
        'spill': spill,
        'fp16': fp16,
        'long': [round(v, 2) for v in longest],
        'short': [round(v, 2) for v in shortest],
        'discard': bool(flags.get('modifies_coverage')),
        'late_zs': bool(flags.get('uses_late_zs_test') or flags.get('uses_late_zs_update')),
    }


def verdict(result):
    if 'error' in result:
        return 'ERROR'
    if result['occupancy'] < 100 or result['reg'] > REGISTER_LIMIT:
        return 'SLOW'
    # У вершинных шейдеров вариант позиции всегда отчитывается ровно пределом регистров
    if result['reg'] == REGISTER_LIMIT and result['kind'] == 'fragment':
        return 'EDGE'
    if result['spill']:
        return 'SPILL'
    return 'ok'


def regression(result, base):
    """Чем результат хуже эталонного: пустая строка - не хуже."""
    if base is None:
        return 'new'
    if 'error' in result:
        return '' if 'error' in base else 'broke'
    if 'error' in base:
        return ''
    notes = []
    order = ['ok', 'SPILL', 'EDGE', 'SLOW']
    if order.index(verdict(result)) > order.index(verdict(base)):
        notes.append('%s->%s' % (verdict(base), verdict(result)))
    if result['reg'] > base['reg']:
        notes.append('reg %+d' % (result['reg'] - base['reg']))
    for index, unit in enumerate('A LS V T'.split()):
        new, old = result['long'][index], base['long'][index]
        if new > old * CYCLE_REGRESSION_RATIO and new - old >= CYCLE_REGRESSION_MIN:
            notes.append('%s %+.2f' % (unit, new - old))
    return ', '.join(notes)


def format_row(job, result, note):
    head = '  %-9s %-10s' % (job.kind, job.program)
    tail = '  ' + job.label
    if 'error' in result:
        return head + ' ERROR  ' + result['error'] + tail
    flags = ''.join(['D' if result['discard'] else '-', 'Z' if result['late_zs'] else '-', 'S' if result['spill'] else '-'])
    fp16 = '-' if result['fp16'] is None else '%d%%' % result['fp16']
    row = head + ' %-5s reg %2d  A %5.2f  LS %5.2f  V %4.2f  T %4.2f  min A %5.2f  fp16 %4s  %s' % (
        verdict(result), result['reg'], result['long'][0], result['long'][1], result['long'][2], result['long'][3],
        result['short'][0], fp16, flags)
    return row + tail + (('  << ' + note) if note else '')


def main():
    parser = argparse.ArgumentParser(description='Runs the renderer GLSL ES programs through Mali Offline Compiler.')
    parser.add_argument('--variants', action='append', default=[],
                        help='list of Scene3D variants (shader_variants.txt from the game, dumpShaders in config/dev/render.json); default: variants.txt next to the tool')
    parser.add_argument('--raw', nargs='+', metavar='NAME=VALUE', help='compile one Scene3D fragment variant with exactly these defines')
    parser.add_argument('--core', default='Mali-G52', help='target GPU (malioc --list)')
    parser.add_argument('--all-rows', action='store_true', help='print every shader, not only problems and changes')
    parser.add_argument('--baseline', default=None, help='baseline file (default: baseline_<core>.json next to the tool)')
    parser.add_argument('--update-baseline', action='store_true', help='write current results as the baseline')
    parser.add_argument('--no-baseline', action='store_true', help='do not compare with the baseline')
    parser.add_argument('--malioc', default=None, help='path to malioc')
    args = parser.parse_args()

    malioc = args.malioc or find_malioc()
    if not malioc:
        print('malioc not found: install Arm Performance Studio, or set MALIOC, or pass --malioc', file=sys.stderr)
        return 2

    jobs = []
    if args.raw:
        try:
            variants = [parse_variant(' '.join(args.raw))]
        except ValueError as error:
            print(error, file=sys.stderr)
            return 2
    else:
        for program in PROGRAMS:
            if not program.startswith('Scene3D'):
                jobs.append(Job(program, 'vertex', '', program + '|vertex', {}))
                jobs.append(Job(program, 'fragment', '', program + '|fragment', {}))
        # Пиксельная стадия у всех программ сцены общая - варианты ниже
        jobs.append(Job('Scene3DColor', 'vertex', '', 'Scene3DColor|vertex', {}))
        jobs.append(Job('Scene3DMesh', 'vertex', '', 'Scene3DMesh|vertex', {}))
        jobs.append(Job('Scene3DMeshColor', 'vertex', '', 'Scene3DMeshColor|vertex', {}))
        jobs.append(Job('Scene3DMeshAnimated', 'vertex', '', 'Scene3DMeshAnimated|vertex', {}))
        jobs.append(Job('Scene3DMeshColorAnimated', 'vertex', '', 'Scene3DMeshColorAnimated|vertex', {}))
        variants = []
        for path in args.variants or [DEFAULT_VARIANTS]:
            if not os.path.isfile(path):
                print('variant list not found: %s' % path, file=sys.stderr)
                return 2
            variants += read_variants(path)
    seen = set()
    for values in variants:
        key = canonical(values)
        if key in seen:
            continue
        seen.add(key)
        jobs.append(Job('Scene3D', 'fragment', variant_label(values), 'Scene3D|' + key, values))

    sources = {job.key: build_source(job.program, job.kind, job.defines) for job in jobs}
    results = {}
    with tempfile.TemporaryDirectory() as work_dir:
        unique = {}
        for job in jobs:
            unique.setdefault((job.kind, sources[job.key]), []).append(job.key)
        with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
            futures = {pool.submit(run_malioc, malioc, args.core, kind, source, work_dir): keys for (kind, source), keys in unique.items()}
            for future in concurrent.futures.as_completed(futures):
                for key in futures[future]:
                    results[key] = future.result()

    baseline_path = args.baseline or os.path.join(TOOL_DIR, 'baseline_%s.json' % args.core)
    baseline = {}
    if not args.no_baseline and not args.raw and os.path.isfile(baseline_path):
        baseline = json.loads(read_text(baseline_path))

    regressions, problems = 0, 0
    for job in jobs:
        result = results[job.key]
        note = regression(result, baseline.get(job.key)) if baseline else ''
        state = verdict(result)
        is_regression = bool(note) and note != 'new'
        regressions += is_regression or (state == 'ERROR' and not baseline)
        problems += state != 'ok'
        if args.all_rows or args.raw or state != 'ok' or note:
            print(format_row(job, result, note))

    variant_count = sum(1 for j in jobs if j.program == 'Scene3D' and j.kind == 'fragment')
    discards = sum(1 for j in jobs if j.kind == 'fragment' and results[j.key].get('discard'))
    print('\n%d shaders (%d Scene3D variants, %d with discard), %d not ok, %d regressions%s' % (
        len(jobs), variant_count, discards, problems, regressions, '' if baseline or args.raw else ' (no baseline)'))
    print('verdict: ok / EDGE = %d registers, the limit / SLOW = over the limit, half thread capacity / SPILL = stack spilling' % REGISTER_LIMIT)
    print('flags: D = discard, Z = late depth test or update, S = stack spilling')

    if args.update_baseline:
        if args.raw:
            print('baseline is not written for --raw', file=sys.stderr)
            return 2
        with open(baseline_path, 'w', encoding='utf-8', newline='\n') as f:
            json.dump(results, f, indent=0, sort_keys=True)
        print('baseline written: %s' % baseline_path)
        return 0
    return 1 if regressions else 0


if __name__ == '__main__':
    sys.exit(main())
