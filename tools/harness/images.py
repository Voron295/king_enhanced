"""Минимальный разбор BMP и PNG и запись PNG без внешних пакетов."""

import struct
import zlib


class Image:
    """Пиксели RGB построчно сверху вниз: bytes длиной width * height * 3."""

    def __init__(self, width, height, rgb):
        self.width = width
        self.height = height
        self.rgb = rgb


def read_bmp(path):
    with open(path, 'rb') as f:
        data = f.read()
    if data[:2] != b'BM':
        raise ValueError('%s: not a BMP' % path)
    offset = struct.unpack_from('<I', data, 10)[0]
    width, height = struct.unpack_from('<ii', data, 18)
    bpp, compression = struct.unpack_from('<HI', data, 28)
    if bpp not in (24, 32) or compression not in (0, 3):
        raise ValueError('%s: unsupported BMP %d bpp, compression %d' % (path, bpp, compression))
    step = bpp // 8
    pitch = (width * step + 3) & ~3
    top_down = height < 0
    height = abs(height)
    rows = []
    for y in range(height):
        src_y = y if top_down else height - 1 - y
        row = data[offset + src_y * pitch:offset + src_y * pitch + width * step]
        rgb = bytearray(width * 3)
        rgb[0::3] = row[2::step]
        rgb[1::3] = row[1::step]
        rgb[2::3] = row[0::step]
        rows.append(bytes(rgb))
    return Image(width, height, b''.join(rows))


def read_png(path):
    """8-битный PNG RGB или RGBA без чересстрочности; альфа отбрасывается."""
    with open(path, 'rb') as f:
        data = f.read()
    if data[:8] != b'\x89PNG\r\n\x1a\n':
        raise ValueError('%s: not a PNG' % path)
    pos = 8
    idat = []
    width = height = color = 0
    while pos < len(data):
        length, kind = struct.unpack_from('>I4s', data, pos)
        body = data[pos + 8:pos + 8 + length]
        if kind == b'IHDR':
            width, height, depth, color, _, _, interlace = struct.unpack('>IIBBBBB', body)
            if depth != 8 or color not in (2, 6) or interlace:
                raise ValueError('%s: unsupported PNG' % path)
        elif kind == b'IDAT':
            idat.append(body)
        elif kind == b'IEND':
            break
        pos += 12 + length
    raw = zlib.decompress(b''.join(idat))
    step = 4 if color == 6 else 3
    stride = width * step
    prev = bytearray(stride)
    rows = []
    for y in range(height):
        start = y * (stride + 1)
        kind = raw[start]
        line = bytearray(raw[start + 1:start + 1 + stride])
        if kind == 1:
            for i in range(step, stride):
                line[i] = (line[i] + line[i - step]) & 0xFF
        elif kind == 2:
            for i in range(stride):
                line[i] = (line[i] + prev[i]) & 0xFF
        elif kind == 3:
            for i in range(stride):
                left = line[i - step] if i >= step else 0
                line[i] = (line[i] + ((left + prev[i]) >> 1)) & 0xFF
        elif kind == 4:
            for i in range(stride):
                a = line[i - step] if i >= step else 0
                b = prev[i]
                c = prev[i - step] if i >= step else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 0xFF
        prev = line
        if step == 4:
            rgb = bytearray(width * 3)
            rgb[0::3] = line[0::4]
            rgb[1::3] = line[1::4]
            rgb[2::3] = line[2::4]
            rows.append(bytes(rgb))
        else:
            rows.append(bytes(line))
    return Image(width, height, b''.join(rows))


def read_image(path):
    return read_png(path) if path.lower().endswith('.png') else read_bmp(path)


def write_png(path, image):
    raw = bytearray()
    stride = image.width * 3
    for y in range(image.height):
        raw.append(0)
        raw += image.rgb[y * stride:(y + 1) * stride]

    def chunk(kind, payload):
        body = kind + payload
        return struct.pack('>I', len(payload)) + body + struct.pack('>I', zlib.crc32(body) & 0xFFFFFFFF)

    header = struct.pack('>IIBBBBB', image.width, image.height, 8, 2, 0, 0, 0)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', header) + chunk(b'IDAT', zlib.compress(bytes(raw), 6)) + chunk(b'IEND', b''))


def diff_pixels(a, b):
    """Число отличающихся пикселей и рамка отличий (x0, y0, x1, y1) либо None."""
    if a.rgb == b.rgb:
        return 0, None
    count = 0
    x0 = y0 = 1 << 30
    x1 = y1 = -1
    stride = a.width * 3
    for y in range(a.height):
        ra = a.rgb[y * stride:(y + 1) * stride]
        rb = b.rgb[y * stride:(y + 1) * stride]
        if ra == rb:
            continue
        for x in range(a.width):
            i = x * 3
            if ra[i:i + 3] != rb[i:i + 3]:
                count += 1
                x0, x1 = min(x0, x), max(x1, x)
                y0, y1 = min(y0, y), max(y1, y)
    return count, (x0, y0, x1, y1)


def diff_image(a, b):
    """Три панели: A, B и отличия (пурпурные поверх затемнённого A)."""
    w, h = a.width, a.height
    out = bytearray()
    stride = w * 3
    for y in range(h):
        ra = a.rgb[y * stride:(y + 1) * stride]
        rb = b.rgb[y * stride:(y + 1) * stride]
        marks = bytearray(stride)
        for x in range(w):
            i = x * 3
            if ra[i:i + 3] != rb[i:i + 3]:
                marks[i:i + 3] = b'\xff\x00\xff'
            else:
                marks[i] = ra[i] // 3
                marks[i + 1] = ra[i + 1] // 3
                marks[i + 2] = ra[i + 2] // 3
        out += ra + rb + marks
    return Image(w * 3, h, bytes(out))
