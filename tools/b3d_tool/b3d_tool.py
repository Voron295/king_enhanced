"""
Просмотр дерева блоков .b3d.

    python b3d_tool.py check <файл|каталог>
    python b3d_tool.py find <файл|каталог> <regex> [--materials]
    python b3d_tool.py dump <файл> [имя_блока] [--depth N]
    python b3d_tool.py links <файл|каталог> <regex>
"""

import argparse
import glob
import os
import re
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import b3d  # noqa: E402


def collect(path):
    if os.path.isdir(path):
        files = glob.glob(os.path.join(path, "**", "*"), recursive=True)
        return sorted(p for p in files if p.lower().endswith(".b3d"))
    return [path]


def block_label(n):
    return n.name or "-"


def describe(f, n):
    info = n.info
    if n.typ in (8, 35):
        s = "mode=%d" % info["mode"]
        if "material" in info:
            s += " mat=%s" % f.material(info["material"])
        if "tris" in info:
            s += " tris=%d" % info["tris"]
        if "faces" in info:
            groups = Counter((x.raw, round(x.intensity, 3), x.material) for x in info["faces"])
            parts = []
            for (raw, inten, mat), k in groups.items():
                kind = "lit" if not raw & 1 else "BAKED"
                parts.append("%dx 0x%X %s I=%g %s" % (k, raw, kind, inten, f.material(mat)))
            s += " faces: " + "; ".join(parts)
        return s
    if n.typ in (6, 36, 7, 37):
        s = "vmode=%d(%s) verts=%d" % (info["vmode"], b3d.VMODE_NAMES.get(info["vmode"], "?"), info["verts"])
        vals = info["vvalues"]
        if info["vmode"] == 3 and vals:
            s += " I=[%g..%g]" % (min(vals), max(vals))
        elif info["vmode"] == 1 and vals:
            s += " rgb=%s" % sorted({tuple(round(c, 2) for c in v) for v in vals})[:4]
        if info.get("link"):
            s += " link=%s" % info["link"]
        return s
    if n.typ == 21:
        return "active=%d lists=%d" % (info["active"], len(n.lists))
    return " ".join("%s=%s" % (k, v) for k, v in info.items() if v)


def cmd_check(args):
    bad = 0
    for p in collect(args.path):
        try:
            f = b3d.B3dFile(p)
            print("OK   %s  materials=%d top=%d" % (p, len(f.materials), len(f.blocks)))
        except Exception as e:
            bad += 1
            print("FAIL %s  %s" % (p, e))
    return 1 if bad else 0


def cmd_find(args):
    pat = re.compile(args.regex, re.I)
    for p in collect(args.path):
        f = b3d.B3dFile(p)
        hits = []
        for path in f.walk():
            if pat.search(path[-1].name or ""):
                hits.append("  [%d] %s" % (path[-1].typ, "/".join(block_label(x) for x in path)))
        mats = [m for m in f.materials if pat.search(m)] if args.materials else []
        if hits or mats:
            print("== %s" % p)
            if mats:
                print("  materials: %s" % ", ".join(mats))
            for h in hits:
                print(h)
    return 0


def cmd_dump(args):
    f = b3d.B3dFile(args.path)

    def emit(n, depth):
        if depth > args.depth:
            return
        print("%s[%d] %s  %s" % ("  " * depth, n.typ, block_label(n), describe(f, n)))
        many = len(n.lists) > 1
        for li, lst in enumerate(n.lists):
            if many and depth < args.depth:
                print("%s-- list %d" % ("  " * (depth + 1), li))
            for c in lst:
                emit(c, depth + 1)

    roots = f.blocks
    if args.block:
        roots = [path[-1] for path in f.walk() if path[-1].name == args.block]
        if not roots:
            print("блок %s не найден" % args.block)
            return 1
    for n in roots:
        emit(n, 0)
    return 0


def cmd_links(args):
    pat = re.compile(args.regex, re.I)
    for p in collect(args.path):
        f = b3d.B3dFile(p)
        for path in f.walk():
            n = path[-1]
            if n.typ == 18 and (pat.search(n.info["space"]) or pat.search(n.info["model"]) or pat.search(n.name)):
                print("%s  %s: space=%s model=%s" % (p, n.name, n.info["space"], n.info["model"]))
    return 0


def main():
    ap = argparse.ArgumentParser(description="Просмотр дерева блоков .b3d")
    sub = ap.add_subparsers(dest="cmd", required=True)

    sp = sub.add_parser("check", help="разобрать файлы и сообщить об ошибках")
    sp.add_argument("path")
    sp.set_defaults(func=cmd_check)

    sp = sub.add_parser("find", help="поиск блоков по имени")
    sp.add_argument("path")
    sp.add_argument("regex")
    sp.add_argument("--materials", action="store_true", help="искать и в именах материалов")
    sp.set_defaults(func=cmd_find)

    sp = sub.add_parser("dump", help="дерево блоков с режимами мешей и форматами граней")
    sp.add_argument("path")
    sp.add_argument("block", nargs="?")
    sp.add_argument("--depth", type=int, default=99)
    sp.set_defaults(func=cmd_dump)

    sp = sub.add_parser("links", help="блоки 18: какая модель поставлена в какой space")
    sp.add_argument("path")
    sp.add_argument("regex")
    sp.set_defaults(func=cmd_links)

    args = ap.parse_args()
    sys.exit(args.func(args))


if __name__ == "__main__":
    main()
