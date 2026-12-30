#!/usr/bin/env python3
"""Генерирует шейдеры бэкендов из Slang (src/graphics/rhi/shaders/*.slang)
в src/graphics/rhi/shaders/generated: HLSL и его байткод DXBC для D3D11, GLSL 330 и GLSL ES 300 для GL.
Сгенерированное хранится в репозитории, сборке Slang не нужен. Описание - README.md рядом."""

import argparse
import concurrent.futures
import glob
import hashlib
import os
import re
import shutil
import subprocess
import sys
import tempfile

TOOL_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_DIR = os.path.dirname(os.path.dirname(TOOL_DIR))
SOURCE_DIR = os.path.join(REPO_DIR, 'src', 'graphics', 'rhi', 'shaders')
OUT_DIR = os.path.join(SOURCE_DIR, 'generated')
STAMP = os.path.join(OUT_DIR, 'stamp.txt')

# Версия, которой сгенерировано то, что лежит в репозитории: другая версия даёт другой код
SLANGC_VERSION = '2024.13'


class Entry:
    def __init__(self, name, source, entry, stage, targets, relaxed=(), defines=None, profile='4_0', es=True, invariant=False):
        self.name = name
        self.source = source
        self.entry = entry
        self.stage = stage
        self.targets = targets
        # Входы стадии и сэмплеры в половинной точности GLSL ES (имена после переименования)
        self.relaxed = relaxed
        self.defines = defines or {}
        # Профиль HLSL и байткода DXBC
        self.profile = profile
        # GLSL ES 300: отложенное освещение на GLES не собирается
        self.es = es
        # invariant gl_Position в GLSL: один текст вершинной стадии в разных программах
        # обязан давать одну и ту же глубину (проигрывание по глубине G-прохода)
        self.invariant = invariant


SCENE_RELAXED = ('vDiffuse', 'vSpecular', 'vFog', 'tex0', 'tex1', 'tex2', 'tex3')

ENTRIES = [
    Entry('quad2d_vs', 'Quad2D.slang', 'VSMain', 'vertex', ('hlsl', 'gl')),
    Entry('sprite2d_ps', 'Quad2D.slang', 'PSTextured', 'fragment', ('hlsl', 'gl')),
    Entry('color2d_ps', 'Quad2D.slang', 'PSColored', 'fragment', ('hlsl', 'gl')),
    Entry('line2d_ps', 'Quad2D.slang', 'PSLine', 'fragment', ('hlsl', 'gl')),
    Entry('sprite2d_linear_ps', 'Quad2D.slang', 'PSTexturedLinear', 'fragment', ('hlsl', 'gl'), es=False),
    Entry('sprite2d_premul_linear_ps', 'Quad2D.slang', 'PSPremultipliedLinear', 'fragment', ('hlsl', 'gl'), es=False),
    Entry('color2d_linear_ps', 'Quad2D.slang', 'PSColoredLinear', 'fragment', ('hlsl', 'gl'), es=False),
    Entry('line2d_linear_ps', 'Quad2D.slang', 'PSLineLinear', 'fragment', ('hlsl', 'gl'), es=False),
    Entry('frame_vs', 'Frame.slang', 'VSMain', 'vertex', ('hlsl', 'gl')),
    Entry('frame_ps', 'Frame.slang', 'PSMain', 'fragment', ('hlsl', 'gl')),
    Entry('frame_sharp_ps', 'Frame.slang', 'PSSharp', 'fragment', ('hlsl', 'gl')),
    Entry('scene_color_vs', 'Scene3D.slang', 'VSColor', 'vertex', ('hlsl', 'gl'), defines={'SCENE_DISCARD': 0}),
    Entry('scene_mesh_vs', 'Scene3D.slang', 'VSMesh', 'vertex', ('hlsl', 'gl'), defines={'SCENE_DISCARD': 0}),
    Entry('scene_mesh_color_vs', 'Scene3D.slang', 'VSMeshColor', 'vertex', ('hlsl', 'gl'), defines={'SCENE_DISCARD': 0}),
    Entry('scene_mesh_anim_vs', 'Scene3D.slang', 'VSMeshAnimated', 'vertex', ('hlsl', 'gl'), defines={'SCENE_DISCARD': 0}),
    Entry('scene_mesh_color_anim_vs', 'Scene3D.slang', 'VSMeshColorAnimated', 'vertex', ('hlsl', 'gl'), defines={'SCENE_DISCARD': 0}),
    Entry('scene_ps', 'Scene3D.slang', 'PSMain', 'fragment', ('hlsl',), defines={'SCENE_DISCARD': 0}),
    Entry('scene_variant_ps', 'Scene3D.slang', 'PSVariant', 'fragment', ('gl',), SCENE_RELAXED, {'SCENE_DISCARD': 0}),
    Entry('scene_variant_discard_ps', 'Scene3D.slang', 'PSVariant', 'fragment', ('gl',), SCENE_RELAXED, {'SCENE_DISCARD': 1}),
    Entry('scene_depth_vs', 'Scene3D.slang', 'VSDepth', 'vertex', ('hlsl', 'gl'), defines={'SCENE_DISCARD': 0}),
    Entry('scene_depth_ps', 'Scene3D.slang', 'PSDepth', 'fragment', ('hlsl', 'gl'), defines={'SCENE_DISCARD': 0}),
    # Сравнение по массиву текстур есть только с 4_1
    Entry('rhitest_vs', 'RhiTest.slang', 'VSTest', 'vertex', ('hlsl', 'gl'), profile='5_0'),
    Entry('rhitest_far_vs', 'RhiTest.slang', 'VSFar', 'vertex', ('hlsl', 'gl'), profile='5_0'),
    Entry('rhitest_write_ps', 'RhiTest.slang', 'PSWrite', 'fragment', ('hlsl', 'gl'), profile='5_0'),
    Entry('rhitest_read_ps', 'RhiTest.slang', 'PSRead', 'fragment', ('hlsl', 'gl'), profile='5_0'),
    Entry('rhitest_fetch_ps', 'RhiTestFetch.slang', 'PSFetch', 'fragment', ('hlsl', 'gl'), profile='5_0'),
    Entry('gbuf_color_vs', 'SceneDeferred.slang', 'VSGColor', 'vertex', ('hlsl', 'gl'), profile='5_0', es=False, invariant=True),
    Entry('gbuf_mesh_vs', 'SceneDeferred.slang', 'VSGMesh', 'vertex', ('hlsl', 'gl'), profile='5_0', es=False, invariant=True),
    Entry('gbuf_mesh_color_vs', 'SceneDeferred.slang', 'VSGMeshColor', 'vertex', ('hlsl', 'gl'), profile='5_0', es=False, invariant=True),
    Entry('gbuf_mesh_anim_vs', 'SceneDeferred.slang', 'VSGMeshAnimated', 'vertex', ('hlsl', 'gl'), profile='5_0', es=False, invariant=True),
    Entry('gbuf_mesh_color_anim_vs', 'SceneDeferred.slang', 'VSGMeshColorAnimated', 'vertex', ('hlsl', 'gl'), profile='5_0', es=False, invariant=True),
    Entry('gbuf_ps', 'SceneDeferred.slang', 'PSGBuffer', 'fragment', ('hlsl',), profile='5_0', es=False),
    Entry('gbuf_variant_ps', 'SceneDeferred.slang', 'PSGBufferVariant', 'fragment', ('gl',), profile='5_0', es=False),
    # Варианты поверхности (rhi::SceneSurface): лужи на мокром и вода с кубом окружения
    Entry('gbuf_puddles_ps', 'SceneDeferred.slang', 'PSGBuffer', 'fragment', ('hlsl',), defines={'SCENE_SURFACE': 1}, profile='5_0', es=False),
    Entry('gbuf_puddles_variant_ps', 'SceneDeferred.slang', 'PSGBufferVariant', 'fragment', ('gl',), defines={'SCENE_SURFACE': 1}, profile='5_0', es=False),
    Entry('gbuf_water_ps', 'SceneDeferred.slang', 'PSGBuffer', 'fragment', ('hlsl',), defines={'SCENE_SURFACE': 2}, profile='5_0', es=False),
    Entry('gbuf_water_variant_ps', 'SceneDeferred.slang', 'PSGBufferVariant', 'fragment', ('gl',), defines={'SCENE_SURFACE': 2}, profile='5_0', es=False),
    Entry('deferred_vs', 'DeferredLight.slang', 'VSFullscreen', 'vertex', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_import_ps', 'DeferredLight.slang', 'PSImport', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_light_ps', 'DeferredLight.slang', 'PSLight', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_resolve_ps', 'DeferredLight.slang', 'PSResolve', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_interior_shadow_ps', 'DeferredLight.slang', 'PSInteriorShadow', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_debug_ps', 'DeferredDebug.slang', 'PSDebugView', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_reflect_ps', 'DeferredReflect.slang', 'PSReflect', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_ssr_source_ps', 'DeferredReflect.slang', 'PSSsrSource', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('deferred_ssr_trace_ps', 'DeferredReflect.slang', 'PSSsrTrace', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('env_transfer_ps', 'EnvProbe.slang', 'PSEnvTransfer', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('env_filter_ps', 'EnvProbe.slang', 'PSEnvFilter', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('env_far_split_ps', 'EnvProbe.slang', 'PSEnvFarSplit', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('env_far_fill_ps', 'EnvProbe.slang', 'PSEnvFarFill', 'fragment', ('hlsl', 'gl'), profile='5_0', es=False),
    Entry('hdr_ps', 'SceneForwardHdr.slang', 'PSForwardHdr', 'fragment', ('hlsl',), profile='5_0', es=False),
    Entry('hdr_variant_ps', 'SceneForwardHdr.slang', 'PSForwardHdrVariant', 'fragment', ('gl',), profile='5_0', es=False),
    Entry('hdr_water_ps', 'SceneForwardHdr.slang', 'PSForwardHdr', 'fragment', ('hlsl',), defines={'SCENE_SURFACE': 2}, profile='5_0', es=False),
    Entry('hdr_water_variant_ps', 'SceneForwardHdr.slang', 'PSForwardHdrVariant', 'fragment', ('gl',), defines={'SCENE_SURFACE': 2}, profile='5_0', es=False),
]

# Пары стадий программ GL: в GLSL 330 и ES 300 выходы вершинной стадии связываются
# со входами пиксельной по имени
GL_PROGRAMS = [
    ('Sprite2D', 'quad2d_vs', 'sprite2d_ps'),
    ('Color2D', 'quad2d_vs', 'color2d_ps'),
    ('Line2D', 'quad2d_vs', 'line2d_ps'),
    ('Sprite2DLinear', 'quad2d_vs', 'sprite2d_linear_ps'),
    ('Sprite2DPremultipliedLinear', 'quad2d_vs', 'sprite2d_premul_linear_ps'),
    ('Color2DLinear', 'quad2d_vs', 'color2d_linear_ps'),
    ('Line2DLinear', 'quad2d_vs', 'line2d_linear_ps'),
    ('Frame', 'frame_vs', 'frame_ps'),
    ('FrameSharp', 'frame_vs', 'frame_sharp_ps'),
    ('Scene3DColor', 'scene_color_vs', 'scene_variant_ps'),
    ('Scene3DColor', 'scene_color_vs', 'scene_variant_discard_ps'),
    ('Scene3DMesh', 'scene_mesh_vs', 'scene_variant_ps'),
    ('Scene3DMesh', 'scene_mesh_vs', 'scene_variant_discard_ps'),
    ('Scene3DMeshColor', 'scene_mesh_color_vs', 'scene_variant_ps'),
    ('Scene3DMeshColor', 'scene_mesh_color_vs', 'scene_variant_discard_ps'),
    ('Scene3DMeshAnimated', 'scene_mesh_anim_vs', 'scene_variant_ps'),
    ('Scene3DMeshAnimated', 'scene_mesh_anim_vs', 'scene_variant_discard_ps'),
    ('Scene3DMeshColorAnimated', 'scene_mesh_color_anim_vs', 'scene_variant_ps'),
    ('Scene3DMeshColorAnimated', 'scene_mesh_color_anim_vs', 'scene_variant_discard_ps'),
    ('Scene3DDepth', 'scene_depth_vs', 'scene_depth_ps'),
    ('RhiTestWrite', 'rhitest_vs', 'rhitest_write_ps'),
    ('RhiTestFar', 'rhitest_far_vs', 'rhitest_write_ps'),
    ('RhiTestRead', 'rhitest_vs', 'rhitest_read_ps'),
    ('RhiTestFetch', 'rhitest_vs', 'rhitest_fetch_ps'),
    ('Scene3DGColor', 'gbuf_color_vs', 'gbuf_variant_ps'),
    ('Scene3DGMesh', 'gbuf_mesh_vs', 'gbuf_variant_ps'),
    ('Scene3DGMeshColor', 'gbuf_mesh_color_vs', 'gbuf_variant_ps'),
    ('Scene3DGMeshAnimated', 'gbuf_mesh_anim_vs', 'gbuf_variant_ps'),
    ('Scene3DGMeshColorAnimated', 'gbuf_mesh_color_anim_vs', 'gbuf_variant_ps'),
    ('DeferredImport', 'deferred_vs', 'deferred_import_ps'),
    ('DeferredLight', 'deferred_vs', 'deferred_light_ps'),
    ('DeferredResolve', 'deferred_vs', 'deferred_resolve_ps'),
    ('DeferredInteriorShadow', 'deferred_vs', 'deferred_interior_shadow_ps'),
    ('DeferredDebug', 'deferred_vs', 'deferred_debug_ps'),
    ('DeferredReflect', 'deferred_vs', 'deferred_reflect_ps'),
    ('DeferredSsrSource', 'deferred_vs', 'deferred_ssr_source_ps'),
    ('DeferredSsrTrace', 'deferred_vs', 'deferred_ssr_trace_ps'),
    ('EnvProbeTransfer', 'deferred_vs', 'env_transfer_ps'),
    ('EnvProbeFilter', 'deferred_vs', 'env_filter_ps'),
    ('EnvProbeFarSplit', 'deferred_vs', 'env_far_split_ps'),
    ('EnvProbeFarFill', 'deferred_vs', 'env_far_fill_ps'),
    ('Scene3DHColor', 'gbuf_color_vs', 'hdr_variant_ps'),
    ('Scene3DHMesh', 'gbuf_mesh_vs', 'hdr_variant_ps'),
    ('Scene3DHMeshColor', 'gbuf_mesh_color_vs', 'hdr_variant_ps'),
    ('Scene3DHMeshAnimated', 'gbuf_mesh_anim_vs', 'hdr_variant_ps'),
    ('Scene3DHMeshColorAnimated', 'gbuf_mesh_color_anim_vs', 'hdr_variant_ps'),
] + [(program, vs, ps) for program, vs in (('Scene3DGColor', 'gbuf_color_vs'), ('Scene3DGMesh', 'gbuf_mesh_vs'), ('Scene3DGMeshColor', 'gbuf_mesh_color_vs'),
                                           ('Scene3DGMeshAnimated', 'gbuf_mesh_anim_vs'), ('Scene3DGMeshColorAnimated', 'gbuf_mesh_color_anim_vs'))
     for ps in ('gbuf_puddles_variant_ps', 'gbuf_water_variant_ps', 'hdr_water_variant_ps')]

GL_VERSIONS = [('gl330', ['--version', '330', '--no-es']), ('es300', ['--version', '300', '--es'])]


class Tools:
    def __init__(self, sdk_bin):
        def find(name, required=True):
            for path in ([os.path.join(sdk_bin, name + ext) for ext in ('.exe', '')] if sdk_bin else []) + [shutil.which(name)]:
                if path and os.path.isfile(path):
                    return path
            if required:
                sys.exit('%s not found: pass --sdk-bin or set VULKAN_SDK' % name)
            return None

        self.slangc = find('slangc')
        self.spirv_dis = find('spirv-dis')
        self.spirv_as = find('spirv-as')
        self.spirv_val = find('spirv-val')
        self.spirv_cross = find('spirv-cross')
        self.glslang = find('glslangValidator', False)
        self.fxc = find_fxc()
        if not self.fxc:
            sys.exit('fxc not found: D3D11 needs precompiled DXBC, install the Windows 10/11 SDK or put fxc on PATH')


def find_fxc():
    found = shutil.which('fxc')
    if found:
        return found
    kits = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/10.*/x64/fxc.exe'), reverse=True)
    return kits[0] if kits else None


def run(cmd, what):
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        sys.exit('%s failed:\n%s\n%s%s' % (what, ' '.join(cmd), result.stdout, result.stderr))
    return result.stdout


def slangc_version(tools):
    out = subprocess.run([tools.slangc, '-v'], capture_output=True, text=True)
    return (out.stdout + out.stderr).strip().split()[0]


def stamp_hash(path):
    """Текст хешируется без CR (checkout может быть в CRLF), байткод - как есть."""
    with open(path, 'rb') as f:
        data = f.read()
    if not path.endswith('.dxbc'):
        data = data.replace(b'\r', b'')
    return hashlib.sha256(data).hexdigest()


def repo_path(path):
    return os.path.relpath(path, REPO_DIR).replace('\\', '/')


def stamp_files():
    """Файлы штампа, пути от корня репозитория: исходники, от которых зависит сгенерированное,
    и байткод D3D11 - его пропажу или порчу при checkout видно без fxc"""
    paths = sorted(glob.glob(os.path.join(SOURCE_DIR, '*.slang'))) + [os.path.abspath(__file__)]
    paths += [os.path.join(OUT_DIR, entry.name + '.dxbc') for entry in ENTRIES if 'hlsl' in entry.targets]
    return [repo_path(p) for p in paths]


def stamp_lines(paths):
    lines = []
    for path in paths:
        full = os.path.join(REPO_DIR, path)
        lines.append('%s %s' % (path, stamp_hash(full) if os.path.isfile(full) else 'missing'))
    return lines


def write_text(path, text):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)


def slang_cmd(tools, entry, target, output):
    cmd = [tools.slangc, os.path.join(SOURCE_DIR, entry.source), '-entry', entry.entry, '-stage', entry.stage,
           '-line-directive-mode', 'none', '-o', output]
    if target == 'hlsl':
        # Профиль поднимается до sm_5_0 из-за GetDimensions, сам код остаётся в пределах 4.0
        cmd += ['-target', 'hlsl', '-profile', 'sm_' + entry.profile, '-DRHI_GL=0', '-warnings-disable', '41012']
    else:
        cmd += ['-target', 'spirv', '-DRHI_GL=1']
    cmd += ['-D%s=%s' % item for item in sorted(entry.defines.items())]
    return cmd


def generated_comment(entry):
    defines = ''.join(' %s=%s' % item for item in sorted(entry.defines.items()))
    return '// Сгенерировано tools/shaders/build_shaders.py из %s (%s%s), не править' % (entry.source, entry.entry, defines)


# --- HLSL

def build_hlsl(tools, entry, work):
    path = os.path.join(work, entry.name + '.hlsl')
    run(slang_cmd(tools, entry, 'hlsl', path), 'slangc ' + entry.name)
    with open(path, encoding='utf-8') as f:
        text = f.read()
    return generated_comment(entry) + '\n' + text.replace('\r', '')


def build_dxbc(tools, entry, source, output):
    # Без ключей оптимизации fxc работает как D3DCompile с flags 0 (/O1): байткод тот же
    profile = ('vs_' if entry.stage == 'vertex' else 'ps_') + entry.profile
    run([tools.fxc, '/nologo', '/T', profile, '/E', entry.entry, '/Fo', output, source], 'fxc ' + entry.name)
    with open(output, 'rb') as f:
        return f.read()


# --- SPIR-V -> GLSL

class SpirvModule:
    """Текст spirv-dis с правками: имена блоков и интерфейса, точность."""

    def __init__(self, text):
        self.lines = text.splitlines()
        self.names = {}
        self.decorations = {}
        self.defs = {}
        for line in self.lines:
            m = re.match(r'\s*OpName (%\S+) "(.*)"$', line)
            if m:
                self.names[m.group(1)] = m.group(2)
            m = re.match(r'\s*OpDecorate (%\S+) (\w+)(.*)$', line)
            if m:
                self.decorations.setdefault(m.group(1), []).append((m.group(2), m.group(3).strip()))
            m = re.match(r'\s*(%\S+) = (Op\w+)(.*)$', line)
            if m:
                self.defs[m.group(1)] = (m.group(2), m.group(3).split())

    def decoration(self, ident, kind):
        for name, value in self.decorations.get(ident, []):
            if name == kind:
                return value
        return None

    def set_name(self, ident, name):
        for i, line in enumerate(self.lines):
            if re.match(r'\s*OpName %s "' % re.escape(ident), line):
                self.lines[i] = re.sub(r'"(.*)"$', '"%s"' % name, line)
        self.names[ident] = name

    def is_float(self, type_id):
        op, args = self.defs.get(type_id, ('', []))
        if op == 'OpTypeFloat':
            return True
        if op == 'OpTypeVector':
            return self.is_float(args[0])
        return False

    def interface(self):
        """Переменные входа и выхода: (id, класс памяти, location или None, builtin или None)."""
        result = []
        for ident, (op, args) in self.defs.items():
            if op == 'OpVariable' and args[1] in ('Input', 'Output'):
                result.append((ident, args[1], self.decoration(ident, 'Location'), self.decoration(ident, 'BuiltIn')))
        return result

    def add_relaxed(self, idents):
        anchor = max(i for i, line in enumerate(self.lines) if 'OpDecorate' in line or 'OpMemberDecorate' in line)
        new = ['               OpDecorate %s RelaxedPrecision' % ident for ident in sorted(idents)]
        self.lines[anchor + 1:anchor + 1] = new
        for ident in idents:
            self.decorations.setdefault(ident, []).append(('RelaxedPrecision', ''))

    def relaxed_ids(self):
        return {ident for ident, items in self.decorations.items() if any(kind == 'RelaxedPrecision' for kind, _ in items)}

    def text(self):
        return '\n'.join(self.lines) + '\n'


def field_name(name):
    """'entryPointParam_VSMain.uv' / 'i.uv' -> 'Uv'."""
    field = name.split('.')[-1]
    return field[:1].upper() + field[1:]


def rename_spirv(module, entry):
    # Блок констант: в GL ищется по имени cbuffer
    for ident, name in list(module.names.items()):
        m = re.match(r'SLANG_ParameterGroup_(\w+)_std140$', name)
        if m:
            module.set_name(ident, m.group(1))
    interface = {}
    for ident, storage, location, builtin in module.interface():
        if builtin is not None:
            continue
        if location is None:
            sys.exit('%s: interface variable %s without location' % (entry.name, module.names.get(ident, ident)))
        if entry.stage == 'vertex':
            name = ('in' if storage == 'Input' else 'v') + field_name(module.names[ident])
        else:
            name = 'v' + field_name(module.names[ident]) if storage == 'Input' else 'rhi_FragColor%s' % ('' if location == '0' else location)
        module.set_name(ident, name)
        interface[(storage, name)] = location
    return interface


def infer_relaxed(module):
    """Распространяет RelaxedPrecision по правилу GLSL ES: операция идёт в половинной
    точности, если все её операнды с плавающей точкой в половинной точности
    (константы не в счёт). Так же - переменные функции по записям в них, загрузки,
    phi, параметры функций по вызовам и результаты вызовов по возвращаемым значениям.
    Иначе spirv-cross объявит промежуточное значение highp"""
    types = {}
    for ident, (op, args) in module.defs.items():
        if args and not op.startswith('OpType') and op not in ('OpLabel', 'OpFunction', 'OpExtInstImport', 'OpString'):
            types[ident] = args[0]
    constants = {ident for ident, (op, _) in module.defs.items() if op.startswith('OpConstant') or op.startswith('OpSpecConstant') or op == 'OpUndef'}

    def is_value_float(ident):
        return ident in types and module.is_float(types[ident])

    pointer_float = {ident for ident, (op, args) in module.defs.items() if op == 'OpTypePointer' and args[0] == 'Function' and module.is_float(args[1])}
    variables = {ident for ident, (op, args) in module.defs.items() if op == 'OpVariable' and args[0] in pointer_float}

    # Источники каждого значения: из чего оно получено
    sources = {}
    params = {}
    returns = {}
    calls = []
    function = None
    for line in module.lines:
        m = re.match(r'\s*(%\S+) = (Op\w+)\s*(.*)$', line)
        if m:
            ident, op, rest = m.group(1), m.group(2), m.group(3).split()
            if op == 'OpFunction':
                function = ident
                params[function] = []
                returns[function] = []
            elif op == 'OpFunctionParameter':
                params[function].append(ident)
            elif op == 'OpFunctionCall':
                calls.append((ident, rest[1], rest[2:]))
            elif op == 'OpLoad':
                sources[ident] = [rest[1]]
            elif op == 'OpPhi':
                sources[ident] = rest[1::2]
            elif op == 'OpExtInst':
                sources[ident] = [a for a in rest[3:] if a.startswith('%')]
            elif op.startswith('OpImageSample') or op.startswith('OpImageFetch') or op.startswith('OpImageGather'):
                # Точность выборки - точность сэмплера
                sources[ident] = [rest[1]]
            elif op in ('OpVariable', 'OpAccessChain', 'OpInBoundsAccessChain') or op.startswith('OpType') or op.startswith('OpConstant') or op.startswith('OpSpecConstant'):
                pass
            elif ident in types:
                sources[ident] = [a for a in rest[1:] if a.startswith('%') and is_value_float(a)]
            continue
        m = re.match(r'\s*OpStore (%\S+) (%\S+)', line)
        if m and m.group(1) in variables:
            sources.setdefault(m.group(1), []).append(m.group(2))
            continue
        m = re.match(r'\s*OpReturnValue (%\S+)', line)
        if m and function:
            returns[function].append(m.group(1))
    for ident, callee, args in calls:
        sources[ident] = returns.get(callee, [])
        for param, arg in zip(params.get(callee, []), args):
            sources.setdefault(param, []).append(arg)

    # Наибольшая неподвижная точка: циклы (переменная цикла, результат прошлой стадии)
    # остаются в половинной точности, пока в них не попадает значение полной
    explicit = module.relaxed_ids()
    relaxed = explicit | {ident for ident, values in sources.items() if values}
    changed = True
    while changed:
        changed = False
        for ident in list(relaxed - explicit):
            values = sources[ident]
            if not all(v in relaxed or v in constants for v in values) or not any(v in relaxed for v in values):
                relaxed.discard(ident)
                changed = True
    module.add_relaxed({ident for ident in relaxed - module.relaxed_ids() if is_value_float(ident) or ident in variables})


def build_gl(tools, entry, work):
    spv = os.path.join(work, entry.name + '.spv')
    run(slang_cmd(tools, entry, 'gl', spv), 'slangc ' + entry.name)
    module = SpirvModule(run([tools.spirv_dis, '--raw-id', spv], 'spirv-dis ' + entry.name))
    interface = rename_spirv(module, entry)
    if entry.relaxed:
        by_name = {name: ident for ident, name in module.names.items()}
        missing = [name for name in entry.relaxed if name not in by_name]
        if missing:
            sys.exit('%s: relaxed names not found: %s' % (entry.name, ' '.join(missing)))
        module.add_relaxed({by_name[name] for name in entry.relaxed})
        infer_relaxed(module)
    asm = os.path.join(work, entry.name + '.spvasm')
    write_text(asm, module.text())
    fixed = os.path.join(work, entry.name + '.fixed.spv')
    run([tools.spirv_as, '--preserve-numeric-ids', '--target-env', 'spv1.5', asm, '-o', fixed], 'spirv-as ' + entry.name)
    run([tools.spirv_val, '--target-env', 'vulkan1.2', fixed], 'spirv-val ' + entry.name)
    outputs = {}
    for version, flags in GL_VERSIONS:
        if version == 'es300' and not entry.es:
            continue
        text = run([tools.spirv_cross, fixed, '--no-420pack-extension'] + flags, 'spirv-cross %s %s' % (entry.name, version))
        first, rest = text.split('\n', 1)
        if entry.invariant:
            rest = 'invariant gl_Position;\n' + rest
        outputs[version] = first + '\n' + generated_comment(entry) + '\n' + rest
    return outputs, interface


def check_glsl(tools, entry, path):
    if not tools.glslang:
        return
    run([tools.glslang, '-S', 'vert' if entry.stage == 'vertex' else 'frag', path], 'glslangValidator ' + os.path.basename(path))


def check_links(interfaces):
    for program, vs, ps in GL_PROGRAMS:
        outputs = {name: loc for (storage, name), loc in interfaces[vs].items() if storage == 'Output'}
        for (storage, name), loc in interfaces[ps].items():
            if storage == 'Input' and outputs.get(name) != loc:
                sys.exit('%s: fragment input %s (location %s) has no vertex output of the same name' % (program, name, loc))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sdk-bin', default=os.path.join(os.environ['VULKAN_SDK'], 'Bin') if os.environ.get('VULKAN_SDK') else None,
                        help='folder with slangc, spirv-cross and SPIRV-Tools (default: $VULKAN_SDK/Bin, then PATH)')
    parser.add_argument('--any-version', action='store_true', help='allow slangc other than %s' % SLANGC_VERSION)
    parser.add_argument('--check', action='store_true', help='only check that the stamp matches the sources')
    args = parser.parse_args()

    if args.check:
        expected = stamp_lines(stamp_files())
        with open(STAMP, encoding='utf-8') as f:
            actual = [line.strip() for line in f if line.strip() and not line.startswith('#')]
        if actual != expected:
            print('generated shaders are out of date: run tools/shaders/build_shaders.py')
            return 1
        print('generated shaders are up to date')
        return 0

    tools = Tools(args.sdk_bin)
    version = slangc_version(tools)
    if version != SLANGC_VERSION and not args.any_version:
        sys.exit('slangc %s, expected %s (--any-version to override)' % (version, SLANGC_VERSION))

    files = {}
    interfaces = {}
    with tempfile.TemporaryDirectory() as work:
        for entry in ENTRIES:
            if 'hlsl' in entry.targets:
                files[entry.name + '.hlsl'] = (entry, build_hlsl(tools, entry, work))
            if 'gl' in entry.targets:
                outputs, interfaces[entry.name] = build_gl(tools, entry, work)
                for name, text in outputs.items():
                    files['%s.%s.glsl' % (entry.name, name)] = (entry, text)
        check_links(interfaces)
        for name, (entry, text) in files.items():
            write_text(os.path.join(work, name), text)

        def compile_file(name, entry):
            path = os.path.join(work, name)
            if name.endswith('.hlsl'):
                return entry.name + '.dxbc', build_dxbc(tools, entry, path, os.path.join(work, entry.name + '.dxbc'))
            check_glsl(tools, entry, path)
            return None

        binaries = {}
        with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
            for result in pool.map(lambda item: compile_file(item[0], item[1][0]), files.items()):
                if result:
                    binaries[result[0]] = result[1]

    os.makedirs(OUT_DIR, exist_ok=True)
    for old in glob.glob(os.path.join(OUT_DIR, '*.hlsl')) + glob.glob(os.path.join(OUT_DIR, '*.glsl')) + glob.glob(os.path.join(OUT_DIR, '*.dxbc')):
        name = os.path.basename(old)
        if name not in files and name not in binaries:
            os.remove(old)
    for name, (_, text) in files.items():
        write_text(os.path.join(OUT_DIR, name), text)
    for name, data in binaries.items():
        with open(os.path.join(OUT_DIR, name), 'wb') as f:
            f.write(data)
    stamp = ['# Хеши исходников (без CR) и байткода DXBC для проверки при конфигурации CMake; slangc %s' % version]
    stamp += stamp_lines(stamp_files())
    write_text(STAMP, '\n'.join(stamp) + '\n')
    print('%d files written to %s' % (len(files) + len(binaries), repo_path(OUT_DIR)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
