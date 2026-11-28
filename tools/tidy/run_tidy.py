"""Прогон clang-tidy по своему коду (src без third_party) с конфигом .clang-tidy из корня.

Отчёт: <out>/tidy.txt (все предупреждения без повторов) и <out>/summary.txt (счёт по
проверкам и подсистемам). С --fix правки собираются в <out>/fixes и применяются
clang-apply-replacements одним проходом, чтобы общий заголовок не правился дважды.
"""

import argparse
import collections
import concurrent.futures
import json
import os
import re
import shutil
import subprocess
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SRC = os.path.join(REPO, "src")
DEFAULT_LLVM = "F:/clang/bin"

# Цель x86 - раскладка как у сборки игры. Встроенный offsetof нужен static_assert'ам
# раскладки: offsetof из UCRT через reinterpret_cast clang константой не считает.
EXTRA_ARGS = [
    "--target=i686-pc-windows-msvc",
    "-D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH",
    "-D_CRT_USE_BUILTIN_OFFSETOF",
    "-Wuninitialized",
    "-Wsometimes-uninitialized",
    "-Wconditional-uninitialized",
]

WARN_RE = re.compile(r"^(?P<file>[A-Za-z]:[^:]+|[^:]+):(?P<line>\d+):(?P<col>\d+): (?P<kind>warning|error): (?P<msg>.*) \[(?P<check>[^\]]+)\]$")


def norm(path):
    return os.path.normcase(os.path.normpath(path))


def own_source(path):
    p = norm(path)
    src = norm(SRC) + os.sep
    return p.startswith(src) and not p.startswith(src + "third_party" + os.sep)


def subsystem(path):
    rel = os.path.relpath(norm(path), norm(SRC)).replace("\\", "/").split("/")
    return "/".join(rel[:2]) if len(rel) > 2 else rel[0]


def run_one(args, entry, fixes_dir, idx):
    cmd = [os.path.join(args.llvm, "clang-tidy.exe"), "-p", args.build, "--quiet"]
    cmd += ["--extra-arg=" + a for a in EXTRA_ARGS]
    if args.checks:
        cmd.append("--checks=" + args.checks)
    if fixes_dir:
        cmd.append("--export-fixes=" + os.path.join(fixes_dir, "f%04d.yaml" % idx))
    cmd.append(entry)
    res = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return entry, res.stdout


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", required=True, help="папка с compile_commands.json")
    ap.add_argument("--out", required=True)
    ap.add_argument("--llvm", default=DEFAULT_LLVM)
    ap.add_argument("--files", default="", help="регулярное выражение по пути .cpp")
    ap.add_argument("--checks", default="", help="переопределение Checks, например -*,modernize-use-default-member-init")
    ap.add_argument("--fix", action="store_true", help="применить автоисправления")
    ap.add_argument("--export-only", action="store_true", help="с --fix: только собрать правки в <out>/fixes, не применять")
    ap.add_argument("-j", type=int, default=os.cpu_count())
    args = ap.parse_args()

    with open(os.path.join(args.build, "compile_commands.json"), encoding="utf-8") as f:
        db = json.load(f)
    flt = re.compile(args.files) if args.files else None
    files = sorted({e["file"] for e in db if own_source(e["file"]) and e["file"].endswith(".cpp")})
    if flt:
        files = [p for p in files if flt.search(p.replace("\\", "/"))]
    if not files:
        sys.exit("нет файлов")

    os.makedirs(args.out, exist_ok=True)
    fixes_dir = None
    if args.fix:
        fixes_dir = os.path.join(args.out, "fixes")
        shutil.rmtree(fixes_dir, ignore_errors=True)
        os.makedirs(fixes_dir)

    seen = {}
    with concurrent.futures.ThreadPoolExecutor(args.j) as pool:
        futs = [pool.submit(run_one, args, p, fixes_dir, i) for i, p in enumerate(files)]
        for n, fut in enumerate(concurrent.futures.as_completed(futs), 1):
            _, out = fut.result()
            for line in out.splitlines():
                m = WARN_RE.match(line.strip())
                if not m or not own_source(m["file"]):
                    continue
                key = (norm(m["file"]), int(m["line"]), int(m["col"]), m["check"], m["msg"])
                seen.setdefault(key, (m["kind"], os.path.normpath(m["file"])))
            print("\r%d/%d" % (n, len(files)), end="", file=sys.stderr)
    print(file=sys.stderr)

    by_check = collections.Counter()
    by_sub = collections.defaultdict(collections.Counter)
    with open(os.path.join(args.out, "tidy.txt"), "w", encoding="utf-8") as f:
        for (path, line, col, check, msg), (kind, orig) in sorted(seen.items()):
            rel = os.path.relpath(orig, SRC).replace("\\", "/")
            f.write("%s:%d:%d: %s: %s [%s]\n" % (rel, line, col, kind, msg, check))
            by_check[check] += 1
            by_sub[subsystem(path)][check] += 1
    with open(os.path.join(args.out, "summary.txt"), "w", encoding="utf-8") as f:
        for check, n in by_check.most_common():
            f.write("%6d  %s\n" % (n, check))
        f.write("\n")
        for sub in sorted(by_sub, key=lambda s: -sum(by_sub[s].values())):
            parts = ", ".join("%s %d" % (c, n) for c, n in by_sub[sub].most_common())
            f.write("%6d  %-28s %s\n" % (sum(by_sub[sub].values()), sub, parts))
    print("%d находок -> %s" % (len(seen), args.out))

    if args.fix and not args.export_only:
        subprocess.run([os.path.join(args.llvm, "clang-apply-replacements.exe"), fixes_dir], check=True)
        print("исправления применены; дальше clang-format по изменённым файлам")


if __name__ == "__main__":
    main()
