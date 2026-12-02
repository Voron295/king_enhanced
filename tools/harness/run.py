"""Один прогон харнесса из папки игры.

Папка игры только читается: игра берёт truck.ini из папки прогона - копию
зафиксированного tools/harness/truck.ini (переменная KING_HARNESS_INI), настройки - из каталога
config папки прогона (переменная KING_HARNESS_CONFIG): config/settings.json собирается из
tools/harness/settings.json и ключей прогона, config/dev - из файлов --dev и ключей прогона
раздела render (config/dev/render.json); журналы (king_debug.log, warn.log, load_times.log,
render_commands.log и другие) пишет в папку прогона.
Прогон дольше --timeout снимается и помечается файлом FAILED.
"""

import argparse
import json
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
DEFAULT_EXE = os.path.join(REPO, 'build-harness', 'Release', 'king_harness.exe')
DEFAULT_RUNS = os.path.join(REPO, 'build-harness', 'runs')
DEFAULT_GAME = os.environ.get('KING_GAME_DIR')
DEFAULT_INI = os.path.join(HERE, 'truck.ini')
DEFAULT_SETTINGS = os.path.join(HERE, 'settings.json')
RENDER_KEYS = ('fps',)
RUN_FILES = ('harness.log', 'stderr.txt', 'FAILED', 'truck.ini', 'debug_ui.ini', 'w', 'view.key')


def patch_ini(data):
    """Ключи оригинала [RENDER] для прогона: без счётчика кадров."""
    keys = RENDER_KEYS
    text = data.decode('latin-1')
    nl = '\r\n' if '\r\n' in text else '\n'
    out = []
    section = ''
    found = False
    for line in text.split(nl):
        s = line.strip()
        if s.startswith('['):
            section = s.upper()
        key = s.split('=')[0].strip().lower() if '=' in s else ''
        if section == '[RENDER]' and key in keys:
            continue
        out.append(line)
        if s.upper() == '[RENDER]':
            found = True
            out.append('fps=off')
    if not found:
        raise SystemExit('truck.ini: no [RENDER] section')
    return nl.join(out).encode('latin-1')


def make_settings(path, args):
    """config/settings.json прогона: зафиксированные значения и ключи прогона."""
    with open(path, encoding='utf-8') as f:
        settings = json.load(f)
    graphics = settings.setdefault('graphics', {})
    display = graphics.setdefault('display', {})
    display['showDialog'] = False
    graphics.setdefault('quality', {})['lighting'] = args.lighting
    return settings


def write_json(path, data):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(data, f, indent=4, ensure_ascii=False)
        f.write('\n')


def make_dev(source, config, args):
    """config/dev прогона: файлы *.json папки source (без неё - умолчания игры), поверх
    в render.json - ключи прогона."""
    target = os.path.join(config, 'dev')
    os.makedirs(target)
    if source:
        for name in os.listdir(source):
            if name.endswith('.json'):
                shutil.copyfile(os.path.join(source, name), os.path.join(target, name))
    path = os.path.join(target, 'render.json')
    render = {}
    if os.path.exists(path):
        with open(path, encoding='utf-8') as f:
            render = json.load(f)
    render['renderApi'] = args.api
    render['scale'] = float(args.scale)
    render['thread'] = args.thread
    render['stats'] = args.stats != 0
    render['commandLogFrames'] = args.cmdlog
    render['rhiTest'] = args.rhitest
    if args.persistent is not None:
        render['persistentBuffers'] = args.persistent
    write_json(path, render)


def clean_run_dir(out):
    os.makedirs(out, exist_ok=True)
    for name in os.listdir(out):
        if name.endswith(('.bmp', '.raw', '.png', '.log')) or name in RUN_FILES:
            os.remove(os.path.join(out, name))
    shutil.rmtree(os.path.join(out, 'diff'), ignore_errors=True)
    shutil.rmtree(os.path.join(out, 'config'), ignore_errors=True)


def dir_size(path):
    return sum(os.path.getsize(os.path.join(path, n)) for n in os.listdir(path) if os.path.isfile(os.path.join(path, n)))


def run(args):
    script = os.path.abspath(args.script)
    out = os.path.abspath(os.path.join(args.runs_dir, args.name))
    exe = os.path.abspath(args.exe)
    if not args.game_dir:
        raise SystemExit('game folder: set KING_GAME_DIR or pass --game-dir')
    game = os.path.abspath(args.game_dir)
    for path in (script, exe, game, args.ini, args.settings) + ((args.dev,) if args.dev else ()):
        if not os.path.exists(path):
            raise SystemExit('not found: ' + path)
    clean_run_dir(out)

    with open(args.ini, 'rb') as f:
        ini = patch_ini(f.read())
    ini_path = os.path.join(out, 'truck.ini')
    with open(ini_path, 'wb') as f:
        f.write(ini)
    config = os.path.join(out, 'config')
    os.makedirs(config)
    write_json(os.path.join(config, 'settings.json'), make_settings(args.settings, args))
    make_dev(args.dev, config, args)

    env = {k: v for k, v in os.environ.items() if not k.startswith('KING_HARNESS_')}
    env['KING_HARNESS_SCRIPT'] = script
    env['KING_HARNESS_OUT'] = out
    env['KING_HARNESS_INI'] = ini_path
    env['KING_HARNESS_CONFIG'] = config
    if args.replay:
        env['KING_HARNESS_REPLAY'] = args.replay
    if args.ui:
        env['KING_HARNESS_UI'] = '1'
    if args.magenta:
        env['KING_HARNESS_MAGENTA'] = '1'
    if args.save_frames:
        env['KING_HARNESS_SAVEFRAMES'] = args.save_frames
    if args.step is not None:
        env['KING_HARNESS_STEP'] = str(args.step)
    if args.fps is not None:
        env['KING_HARNESS_FPS'] = str(args.fps)
    if args.dtfile:
        env['KING_HARNESS_DTFILE'] = os.path.abspath(args.dtfile)
    if args.simlog:
        env['KING_HARNESS_SIMLOG'] = '1'
    if args.heap_fill is not None:
        env['KING_HARNESS_HEAPFILL'] = str(args.heap_fill)
    if args.realtime:
        env['KING_HARNESS_REALTIME'] = '1'
    for item in args.env or []:
        name, _, value = item.partition('=')
        env[name] = value

    started = time.time()
    failure = None
    code = None
    with open(os.path.join(out, 'stderr.txt'), 'wb') as err:
        proc = subprocess.Popen([exe], cwd=game, env=env, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=err)
        try:
            code = proc.wait(timeout=args.timeout)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
            failure = 'timeout %d s' % args.timeout

    log = os.path.join(out, 'harness.log')
    lines = open(log, encoding='utf-8', errors='replace').read().splitlines() if os.path.exists(log) else []
    if failure is None and code != 0:
        failure = 'exit code %s' % code
    if failure is None and not any(line.endswith(' quit') for line in lines):
        failure = 'no quit in harness.log'
    if failure:
        with open(os.path.join(out, 'FAILED'), 'w') as f:
            f.write(failure + '\n')
        print('FAILED: %s %s' % (args.name, failure))

    images = sum(1 for n in os.listdir(out) if n.endswith('.png'))
    print('== %s exit %s png %d, %.1f MB, %.0f s' % (args.name, code, images, dir_size(out) / 1048576.0, time.time() - started))
    for line in lines:
        if line.startswith(('game start', 'summary', 'thumb', 'photo', 'togglefs', 'replaystate', 'script', 'clockx')):
            print('  ' + line)
    return 1 if failure else 0


def make_parser():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--name', required=True, help='папка прогона внутри --runs-dir')
    p.add_argument('--script', required=True, help='сценарий (tools/harness/scenarios/*.txt)')
    p.add_argument('--api', default='d3d11', choices=('d3d11', 'gl'))
    p.add_argument('--scale', default='1', help='scale в dev/render.json')
    p.add_argument('--thread', default=0, type=int, help='thread в dev/render.json: 0, 1, 2')
    p.add_argument('--replay', help='имя записи (без .tr) для воспроизведения')
    p.add_argument('--ui', action='store_true', help='слой imgui (окно настроек графики, отладка) - в кадре игры и в снимках')
    p.add_argument('--magenta', action='store_true', help='пурпурная заливка начала кадра и журнал очисток')
    p.add_argument('--save-frames', help='кадры от начала игры в PNG: "a-b,c"')
    p.add_argument('--step', type=int, help='шаг кадра игры в мс (по умолчанию 33)')
    p.add_argument('--fps', type=int, help='частота кадров часов прогона (по умолчанию 30); кадры сценария - в 1/30 с')
    p.add_argument('--dtfile', help='длины кадров игры в секундах, по одной в строке: часы идут по ним от первого кадра игры (повтор неровного хода)')
    p.add_argument('--simlog', action='store_true', help='sim.log: строка на каждый проход расчёта (время игры, машина игрока, хеш состояния)')
    p.add_argument('--heap-fill', type=int, help='байт заливки памяти из operator new (0..255): неинициализированное читается одинаково')
    p.add_argument('--stats', default=0, type=int, help='stats в dev/render.json')
    p.add_argument('--cmdlog', default=0, type=int, help='commandLogFrames в dev/render.json')
    p.add_argument('--lighting', default='forward', choices=('forward', 'deferred'), help='graphics.quality.lighting в settings.json')
    p.add_argument('--rhitest', action='store_true', help='rhiTest в dev/render.json: самотест RHI при создании устройства, итог - в king_debug.log прогона')
    p.add_argument('--realtime', action='store_true', help='замер: с начала игры настоящее время, без хешей и снимков, строки stats в журнал (вместе с --stats 1)')
    p.add_argument('--persistent', type=int, help='persistentBuffers в dev/render.json (2 - кольца и на настольном GL); без ключа - как в файлах --dev')
    p.add_argument('--env', action='append', metavar='NAME=VALUE', help='дополнительная переменная окружения игры')
    p.add_argument('--timeout', default=300, type=int, help='секунд на прогон')
    p.add_argument('--exe', default=DEFAULT_EXE)
    p.add_argument('--game-dir', default=DEFAULT_GAME)
    p.add_argument('--ini', default=DEFAULT_INI, help='truck.ini, от которого строится ini прогона; по умолчанию - зафиксированный tools/harness/truck.ini, чтобы эталон не зависел от настроек игры')
    p.add_argument('--settings', default=DEFAULT_SETTINGS, help='settings.json, от которого строятся настройки прогона; по умолчанию - зафиксированный tools/harness/settings.json')
    p.add_argument('--dev', help='папка с файлами config/dev/*.json прогона (headlights.json, weather.json, shadows.json и т.п.); без неё - умолчания игры')
    p.add_argument('--runs-dir', default=DEFAULT_RUNS)
    return p


if __name__ == '__main__':
    sys.exit(run(make_parser().parse_args()))
