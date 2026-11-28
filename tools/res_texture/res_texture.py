"""Текстуры бинарного ресурса модуля (.res / .rmp): список и перекодировка в 24/32 бита.

Нужен для проверки загрузки 24- и 32-битных текстур: в поставке игры таких нет.
Исходный файл не меняется, копия пишется в указанную папку.

  res_texture.py list <файл.res>
  res_texture.py convert <файл.res> <папка> [--texture ИМЯ ...] [--all] [--bits 24|32]
                 [--bottom-up] [--no-pfrm] [--alpha-ramp] [--memfix] [--rmp]

Формат .res: строки до нулевого байта; секция - строка "КЛЮЧ число", затем записи.
У файловых записей (TEXTUREFILES, MASKFILES, SOUNDFILES, PALETTEFILES, BACKFILES) за
строкой идут int32 размер и тело. Тело текстуры - заголовок TGA (18 байт), необязательная
секция LOFF в поле ID (ссылка на цепочку чанков LVLS/LVMP/PFRM/ENDR от начала тела),
палитра, пиксели.
"""

import argparse
import os
import struct
import sys

FILE_SECTIONS = {"TEXTUREFILES", "MASKFILES", "SOUNDFILES", "PALETTEFILES", "BACKFILES"}
LINE_SECTIONS = {"COLORS", "EFFECTS", "SOUNDS", "MATERIALS"}

TGA_TOP_ORIGIN = 0x20


def read_cstr(data, pos):
    end = data.index(b"\0", pos)
    return data[pos:end].decode("latin-1"), end + 1


class TextureEntry:
    def __init__(self, line, line_pos, body_pos, size):
        self.line = line
        self.line_pos = line_pos
        self.body_pos = body_pos
        self.size = size
        tokens = line.split()
        self.name = tokens[0] if tokens else ""
        self.flags = tokens[1:]


def parse_res(data):
    """Записи TEXTUREFILES в порядке файла"""
    textures = []
    pos = 0
    while pos < len(data):
        line, pos = read_cstr(data, pos)
        tokens = line.split()
        if not tokens:
            continue
        key = tokens[0]
        count = int(tokens[1]) if len(tokens) > 1 else 0
        if key in LINE_SECTIONS:
            done = 0
            while done < count:
                entry, pos = read_cstr(data, pos)
                if entry.split():
                    done += 1
        elif key in FILE_SECTIONS:
            done = 0
            while done < count:
                line_pos = pos
                entry, pos = read_cstr(data, pos)
                if key == "SOUNDFILES" and not entry.split():
                    continue
                (size,) = struct.unpack_from("<i", data, pos)
                pos += 4
                if key == "TEXTUREFILES":
                    textures.append(TextureEntry(entry, line_pos, pos, size))
                pos += size
                if entry.split():
                    done += 1
        else:
            raise ValueError(f"неизвестный ключ {key!r} по смещению {pos}")
    return textures


class TextureInfo:
    """Заголовок текстуры по правилам ReadTextureHeaderFromFile"""

    def __init__(self, body):
        (self.id_len, self.has_palette, self.image_type, _, self.color_count, self.color_bits,
         _, _, self.width, self.height, self.bits, self.descriptor) = struct.unpack_from("<BBBHHBHHHHBB", body, 0)
        self.masks = None
        self.chunks = []
        if self.id_len > 0 and body[18:22] == b"LOFF":
            (four, chain) = struct.unpack_from("<ii", body, 22)
            pos = chain
            while pos + 8 <= len(body):
                tag = body[pos:pos + 4].decode("latin-1")
                (size,) = struct.unpack_from("<i", body, pos + 4)
                self.chunks.append(tag)
                if tag == "PFRM":
                    self.masks = struct.unpack_from("<IIII", body, pos + 8)
                elif tag not in ("LVLS", "LVMP"):
                    break
                pos += 8 + ((size + 3) & ~3)
        palette_size = self.color_count * 3 if self.has_palette else 0
        self.pixel_pos = 18 + self.id_len + palette_size

    def format_name(self):
        if self.masks:
            r, g, b, a = self.masks
            known = {
                (0x7C00, 0x3E0, 0x1F, 0): "555",
                (0xF800, 0x7E0, 0x1F, 0): "565",
                (0xF00, 0xF0, 0xF, 0xF000): "4444",
                (0xFF0000, 0xFF00, 0xFF, 0): "888",
                (0xFF0000, 0xFF00, 0xFF, 0xFF000000): "8888",
            }
            return known.get((r, g, b, a), "bump?")
        if self.image_type == 1:
            return "pal8"
        if self.bits == 16:
            return "555"  # без PFRM 16-битная текстура в заезде читается как 555
        if self.bits == 24:
            return "888"
        if self.bits == 32:
            return "8888"
        return "?"


def expand(value, bits):
    return (value << (8 - bits)) | (value >> (2 * bits - 8)) if bits < 8 else value


def decode16(pixel, fmt):
    """16-битный пиксель в (b, g, r, a)"""
    if fmt == "565":
        return expand(pixel & 0x1F, 5), expand((pixel >> 5) & 0x3F, 6), expand(pixel >> 11, 5), 255
    if fmt == "555":
        return expand(pixel & 0x1F, 5), expand((pixel >> 5) & 0x1F, 5), expand((pixel >> 10) & 0x1F, 5), 255
    if fmt == "4444":
        return (pixel & 0xF) * 17, ((pixel >> 4) & 0xF) * 17, ((pixel >> 8) & 0xF) * 17, (pixel >> 12) * 17
    raise ValueError(fmt)


def convert_body(body, args):
    info = TextureInfo(body)
    fmt = info.format_name()
    if info.image_type != 2 or info.bits != 16 or fmt not in ("565", "555", "4444"):
        return None, f"пропуск: {fmt}, {info.bits} бит"
    w, h = info.width, info.height
    top_down = (info.descriptor & TGA_TOP_ORIGIN) != 0
    src = body[info.pixel_pos:info.pixel_pos + w * h * 2]
    rows = []
    for y in range(h):
        row = bytearray()
        for x in range(w):
            (p,) = struct.unpack_from("<H", src, (y * w + x) * 2)
            b, g, r, a = decode16(p, fmt)
            if args.alpha_ramp:
                a = a * x // max(w - 1, 1)
            row += bytes((b, g, r)) if args.bits == 24 else bytes((b, g, r, a))
        rows.append(bytes(row))
    # Строки в порядке изображения сверху вниз, затем раскладка по выходному флагу
    if not top_down:
        rows.reverse()
    if args.bottom_up:
        rows.reverse()
    pixels = b"".join(rows)

    # Альфа из 4444 или рампы; у 32-битной текстуры без неё маски PFRM - 888 (четвёртый байт не альфа)
    alpha = args.bits == 32 and (fmt == "4444" or args.alpha_ramp)
    if args.bits == 24:
        target = "888"
    elif args.no_pfrm:
        target = "8888"
    else:
        target = "8888" if alpha else "888"
    descriptor = (0 if args.bottom_up else TGA_TOP_ORIGIN) | (8 if args.bits == 32 else 0)
    id_len = 0 if args.no_pfrm else 12
    header = struct.pack("<BBBHHBHHHHBB", id_len, 0, 2, 0, 0, 0, 0, 0, w, h, args.bits, descriptor)
    out = bytearray(header)
    if not args.no_pfrm:
        chain = len(header) + 12 + len(pixels)
        out += b"LOFF" + struct.pack("<ii", 4, chain)
    out += pixels
    if not args.no_pfrm:
        alpha_mask = 0xFF000000 if target == "8888" else 0
        out += b"PFRM" + struct.pack("<iIIII", 0x10, 0xFF0000, 0xFF00, 0xFF, alpha_mask)
        out += b"ENDR" + struct.pack("<i", 0)
    order = ", снизу вверх" if args.bottom_up else ""
    return bytes(out), f"{fmt} -> {target}, {args.bits} бит{order}"


def with_memfix(line):
    tokens = line.split()
    if len(tokens) == 1:
        return f"{tokens[0]} memfix"
    if tokens[1] == "noload" and "memfix" not in tokens:
        return " ".join(tokens[:2] + ["memfix"] + tokens[2:])
    return line


def cmd_list(args):
    data = open(args.res, "rb").read()
    for tex in parse_res(data):
        info = TextureInfo(data[tex.body_pos:tex.body_pos + tex.size])
        origin = "top" if info.descriptor & TGA_TOP_ORIGIN else "bottom"
        print(f"{tex.name:32} {' '.join(tex.flags):16} {info.width:5}x{info.height:<5} "
              f"{info.bits:2}bit {info.format_name():6} {origin:6} {','.join(info.chunks)}")


def cmd_convert(args):
    if args.bits == 24 and args.alpha_ramp:
        sys.exit("--alpha-ramp требует --bits 32")
    data = open(args.res, "rb").read()
    textures = parse_res(data)
    wanted = set(args.texture or [])
    out = bytearray()
    pos = 0
    converted = 0
    for tex in textures:
        if not args.all and tex.name not in wanted:
            continue
        body = data[tex.body_pos:tex.body_pos + tex.size]
        new_body, note = convert_body(body, args)
        print(f"{tex.name}: {note}")
        if new_body is None:
            continue
        line = with_memfix(tex.line) if args.memfix else tex.line
        out += data[pos:tex.line_pos]
        out += line.encode("latin-1") + b"\0"
        out += struct.pack("<i", len(new_body))
        out += new_body
        pos = tex.body_pos + tex.size
        converted += 1
    out += data[pos:]
    if not converted:
        sys.exit("ни одной текстуры не перекодировано")
    name = os.path.basename(args.res)
    if args.rmp:
        name = os.path.splitext(name)[0] + ".rmp"
    os.makedirs(args.out, exist_ok=True)
    path = os.path.join(args.out, name)
    if os.path.abspath(path) == os.path.abspath(args.res):
        sys.exit("выходной файл совпадает с исходным")
    with open(path, "wb") as f:
        f.write(out)
    print(f"{converted} текстур -> {path}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("list")
    p.add_argument("res")
    p.set_defaults(func=cmd_list)
    p = sub.add_parser("convert")
    p.add_argument("res")
    p.add_argument("out", help="папка для копии")
    p.add_argument("--texture", action="append", help="имя текстуры, можно несколько раз")
    p.add_argument("--all", action="store_true", help="все 16-битные текстуры")
    p.add_argument("--bits", type=int, choices=(24, 32), default=32)
    p.add_argument("--bottom-up", action="store_true", help="строки снизу вверх")
    p.add_argument("--no-pfrm", action="store_true", help="без масок PFRM: формат по глубине")
    p.add_argument("--alpha-ramp", action="store_true", help="альфа от 0 слева до исходной справа")
    p.add_argument("--memfix", action="store_true", help="флаг memfix: полное чтение вместо потока")
    p.add_argument("--rmp", action="store_true", help="записать как .rmp (отображение файла)")
    p.set_defaults(func=cmd_convert)
    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
