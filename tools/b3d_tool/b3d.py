"""
Чтение дерева блоков .b3d (King of the Road).

Формат каждого типа блока повторяет ReadFromFile нативных классов из
src/game/blocks (диспетчер типов - LoadBlock в BlockLoad.cpp, обход
корня - GameModule::LoadB3D). Геометрия не сохраняется: читаются только
дерево, имена, ссылки, режимы мешей и форматы граней.

Маркеры: 111/222 - начало/конец секции блоков, 333/555 - начало/конец блока,
444 - конец списка детей.
"""

import struct

SECTION_BEGIN, SECTION_END = 111, 222
BLOCK_BEGIN, LIST_END, BLOCK_END = 333, 444, 555

# Режим вершин блоков 36/37 (младший байт слова формата)
VMODE_NAMES = {0: "none", 1: "rgb", 2: "normals", 3: "intensity"}

# Файловый тип примитива коллизии -> ShapeData::mType
SHAPE_KIND = {12: 5, 13: 0, 14: 1, 15: 2, 16: 3, 17: 4, 20: 7, 23: 6}


class B3dError(Exception):
    pass


class Reader:
    def __init__(self, data):
        self.d = data
        self.p = 0

    def i(self):
        v = struct.unpack_from("<i", self.d, self.p)[0]
        self.p += 4
        return v

    def f(self):
        v = struct.unpack_from("<f", self.d, self.p)[0]
        self.p += 4
        return v

    def skip(self, n):
        self.p += n

    def name(self):
        b = self.d[self.p:self.p + 32]
        self.p += 32
        return b.split(b"\0")[0].decode("cp1251", "replace")

    def expect(self, marker):
        m = self.i()
        if m != marker:
            raise B3dError("ожидался маркер %d, прочитано %d на 0x%X" % (marker, m, self.p - 4))


class Node:
    def __init__(self, typ, name, offset):
        self.typ = typ
        self.name = name
        self.offset = offset
        self.info = {}
        # Списки детей (у переключателя 21 и LOD-блоков их несколько)
        self.lists = []

    def walk(self, path=()):
        path = path + (self,)
        yield path
        for lst in self.lists:
            for child in lst:
                yield from child.walk(path)


class Face:
    __slots__ = ("raw", "intensity", "material", "verts")

    def __init__(self, raw, intensity, material, verts):
        self.raw = raw
        self.intensity = intensity
        self.material = material
        self.verts = verts

    # Бит 0x1 в файле инвертирован: стоит - грань не освещается лампами
    @property
    def lit(self):
        return not (self.raw & 1)


def _children(r, node, expected, real):
    for slot in range(real):
        # У BSP-узла (тип 2) слота 1 в файле нет
        if node.typ == 2 and slot == 1:
            node.lists.append([])
            continue
        lst = []
        while True:
            if expected == 0 and slot == real - 1:
                break
            m = r.i()
            if m != BLOCK_BEGIN:
                if m != LIST_END:
                    raise B3dError("неожиданный маркер %d на 0x%X" % (m, r.p - 4))
                break
            lst.append(_block(r))
            expected -= 1
            r.expect(BLOCK_END)
        node.lists.append(lst)


def _shape_params(r):
    r.i()
    r.i()
    r.skip(4 * r.i())


def _shape(r, kind, count=0):
    if kind in (1, 2, 5):
        r.skip(16)
    elif kind in (3, 4):
        r.skip(32)
    elif kind == 6:
        for _ in range(r.i()):
            r.skip(12 * r.i())
    elif kind == 7:
        r.skip(12 * count)


def _mesh_vertices(r, fmt):
    uvc = fmt >> 8
    mode = fmt & 0xFF
    count = r.i()
    values = []
    for _ in range(count):
        r.skip(20 + 8 * uvc)
        if mode in (1, 2):
            v = struct.unpack_from("<3f", r.d, r.p)
            r.skip(12)
            if mode == 1:
                values.append(v)
        elif mode == 3:
            values.append(r.f())
    return count, uvc, values


def _face(r):
    raw = r.i()
    fmt = raw ^ 1
    layers = (fmt >> 8) & 0xFF
    intensity = r.f()
    r.i()
    material = r.i()
    verts = r.i()
    if fmt & 0x2:
        layers += 1
    for _ in range(verts):
        r.i()
        if fmt & 0x2:
            r.skip(8 * layers)
        if fmt & 0x10:
            if fmt & 1:
                if fmt & 0x20:
                    r.skip(12)
            elif fmt & 0x20:
                r.skip(4)
    return Face(raw, intensity, material, verts)


def _block(r):
    offset = r.p
    name = r.name()
    t = r.i()
    n = Node(t, name, offset)
    info = n.info
    if t == 2:
        r.skip(32)
        _children(r, n, r.i(), 3)
    elif t == 3:
        r.skip(16)
        _children(r, n, r.i(), 1)
    elif t == 4:
        r.skip(16)
        info["space"] = r.name()
        info["link"] = r.name()
        _children(r, n, r.i(), 1)
    elif t == 5:
        # Имена env*/lamp* читаются другими ридерами, но раскладка та же
        r.skip(16)
        info["link"] = r.name()
        _children(r, n, r.i(), 1)
    elif t in (6, 36, 7, 37):
        r.skip(16)
        if t in (6, 36):
            info["space"] = r.name()
        info["link"] = r.name()
        fmt = r.i() if t in (36, 37) else 0
        info["vmode"] = fmt & 0xFF
        info["verts"], info["extra_uv"], info["vvalues"] = _mesh_vertices(r, fmt)
        _children(r, n, r.i(), 1)
    elif t in (8, 35):
        r.skip(16)
        mode = 0
        if t == 35:
            mode = r.i()
            info["material"] = r.i()
        info["mode"] = mode
        count = r.i()
        if mode == 3:
            r.skip(32 * count)
            info["tris"] = count
        else:
            info["faces"] = [_face(r) for _ in range(count)]
    elif t in (9, 10, 11, 22):
        r.skip(16)
        _shape(r, {9: 5, 22: 5, 10: 1, 11: 3}[t])
        _children(r, n, r.i(), 2)
    elif t in SHAPE_KIND:
        kind = SHAPE_KIND[t]
        if kind == 6:
            _shape_params(r)
            _shape(r, 6)
        elif kind == 7:
            r.skip(16)
            count = r.i()
            _shape_params(r)
            _shape(r, 7, count)
        else:
            r.skip(16)
            _shape(r, kind)
            _shape_params(r)
    elif t == 18:
        r.skip(16)
        info["space"] = r.name()
        info["model"] = r.name()
    elif t == 19:
        _children(r, n, r.i(), 1)
    elif t == 21:
        r.skip(16)
        real = r.i()
        info["active"] = r.i()
        _children(r, n, r.i(), real)
    elif t == 24:
        r.skip(48)
        r.i()
        _children(r, n, r.i(), 1)
    elif t == 25:
        r.skip(12)
        info["sound"] = r.name()
        r.skip(44)
    elif t == 26:
        r.skip(52)
        _children(r, n, r.i(), 1)
    elif t == 27:
        r.skip(32)
        info["material"] = r.i()
    elif t == 28:
        r.skip(28)
        for _ in range(r.i()):
            flags = r.i()
            r.skip(12)
            points = r.i()
            ring = ((flags >> 8) + 1) if flags & 2 else 0
            r.skip(points * (8 + 8 * ring))
    elif t == 29:
        r.skip(16)
        count = r.i()
        r.i()
        r.skip(16 + 4 * count)
        _children(r, n, r.i(), count)
    elif t == 30:
        r.skip(16)
        info["link"] = r.name()
        r.skip(24)
    elif t == 31:
        r.skip(16)
        count = r.i()
        r.skip(16 + 4 + 12 + 8 * count)
    elif t == 33:
        r.skip(16 + 72)
        _children(r, n, r.i(), 1)
    elif t == 34:
        r.skip(20)
        r.skip(16 * r.i())
    elif t == 39:
        r.skip(36)
        _children(r, n, r.i(), 1)
    elif t == 40:
        r.skip(16)
        info["link"] = r.name()
        info["callback"] = r.name()
        _shape_params(r)
    elif t == 41:
        r.skip(16)
        r.skip(4 * r.i())
        _children(r, n, r.i(), 1)
    else:
        raise B3dError("неизвестный тип блока %d (%s) на 0x%X" % (t, name, offset))
    return n


class B3dFile:
    def __init__(self, path):
        with open(path, "rb") as fp:
            data = fp.read()
        r = Reader(data)
        r.skip(4)
        r.i()
        mat_offset = r.i()
        r.i()
        block_offset = r.i()
        r.i()

        self.materials = []
        if mat_offset:
            r.p = 4 * mat_offset
            self.materials = [r.name() for _ in range(r.i())]

        self.blocks = []
        if not block_offset:
            return
        r.p = 4 * block_offset
        r.expect(SECTION_BEGIN)
        while True:
            m = r.i()
            while m == LIST_END:
                m = r.i()
            if m == SECTION_END:
                break
            if m != BLOCK_BEGIN:
                raise B3dError("неожиданный маркер %d на 0x%X" % (m, r.p - 4))
            start = r.p
            name = r.name()
            t = r.i()
            if t == 0:
                r.skip(0x2C)
                self.blocks.append(Node(0, name, start))
            elif t == 1:
                n = Node(1, name, start)
                n.info["space"] = r.name()
                n.info["room"] = r.name()
                self.blocks.append(n)
            else:
                r.p = start
                self.blocks.append(_block(r))
            r.expect(BLOCK_END)

    def material(self, idx):
        if 0 <= idx < len(self.materials):
            return self.materials[idx]
        return "#%d" % idx

    def walk(self):
        for b in self.blocks:
            yield from b.walk()
