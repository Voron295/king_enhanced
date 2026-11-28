"""Сравнение двух прогонов харнесса.

Сравниваются хеши итогового изображения каждого кадра (строки img), хеш состояния
игры (строки state), миниатюры, фото и переключения окна, затем снимки BMP с
одинаковыми именами попиксельно. Код возврата 0 - прогоны совпали.
"""

import argparse
import os
import sys

import images

EXTRA_PREFIXES = ('thumb ', 'photo ', 'togglefs', 'game start', 'frame ', 'replaystate')


def parse_log(run_dir):
    frames, states, extra = {}, {}, {}
    path = os.path.join(run_dir, 'harness.log')
    for line in open(path, encoding='utf-8', errors='replace'):
        p = line.split()
        if line.startswith('img '):
            frames[int(p[1])] = (p[2], p[4])
        elif line.startswith('state '):
            states[int(p[1])] = line.strip()
        elif line.startswith(EXTRA_PREFIXES):
            extra[' '.join(p[:2])] = line.strip()
    return frames, states, extra


def snapshots(run_dir):
    """Снимки прогона по имени без расширения; PNG и BMP (прогоны старых сборок)."""
    result = {}
    for name in os.listdir(run_dir):
        stem, ext = os.path.splitext(name)
        if ext.lower() in ('.png', '.bmp') and not stem.endswith('_hl'):
            result.setdefault(stem, os.path.join(run_dir, name))
    return result


def same_file(a, b):
    if os.path.getsize(a) != os.path.getsize(b):
        return False
    with open(a, 'rb') as fa, open(b, 'rb') as fb:
        return fa.read() == fb.read()


def ranges(items):
    out = []
    for value in items:
        if out and value == out[-1][1] + 1:
            out[-1][1] = value
        else:
            out.append([value, value])
    return out


def parse_ignore(text):
    """Кадры от начала игры "1,1262-1470" -> множество."""
    result = set()
    for item in filter(None, (text or '').split(',')):
        a, _, b = item.partition('-')
        result.update(range(int(a), int(b or a) + 1))
    return result


def compare(a, b, diff_dir=None, ignore=None):
    ignore = ignore or set()
    fa, sa, ea = parse_log(a)
    fb, sb, eb = parse_log(b)
    ok = True

    common = sorted(set(fa) & set(fb))
    differing = [f for f in common if fa[f][1] != fb[f][1] and int(fa[f][0][1:]) not in ignore]
    print('frames %d/%d compared %d differing %d' % (len(fa), len(fb), len(common), len(differing)))
    if differing:
        ok = False
        spans = ['%s-%s' % (fa[s][0], fa[e][0]) if s != e else fa[s][0] for s, e in ranges(differing)]
        print('  differing (from game start): ' + ' '.join(spans[:60]) + (' ...' if len(spans) > 60 else ''))
    if len(fa) != len(fb):
        ok = False

    state_diff = [k for k in sorted(set(sa) | set(sb)) if sa.get(k) != sb.get(k)]
    print('state lines %d/%d differing %d' % (len(sa), len(sb), len(state_diff)))
    if state_diff:
        ok = False
        k = state_diff[0]
        print('  first: %s | %s' % (sa.get(k), sb.get(k)))

    for k in sorted(set(ea) | set(eb)):
        if ea.get(k) != eb.get(k):
            ok = False
            print('DIFF %s | %s' % (ea.get(k), eb.get(k)))

    sa_images = snapshots(a)
    sb_images = snapshots(b)
    names = sorted(sa_images)
    bad = 0
    for name in names:
        if name not in sb_images:
            print('%-28s missing in B' % name)
            bad += 1
            continue
        pa, pb = sa_images[name], sb_images[name]
        if os.path.splitext(pa)[1] == os.path.splitext(pb)[1] and same_file(pa, pb):
            continue
        ia = images.read_image(pa)
        ib = images.read_image(pb)
        if (ia.width, ia.height) != (ib.width, ib.height):
            print('%-28s size %dx%d vs %dx%d' % (name, ia.width, ia.height, ib.width, ib.height))
            bad += 1
            continue
        count, box = images.diff_pixels(ia, ib)
        if count:
            bad += 1
            print('%-28s DIFF %7d px bbox %d,%d-%d,%d' % ((name, count) + box))
            out = diff_dir or os.path.join(b, 'diff')
            os.makedirs(out, exist_ok=True)
            images.write_png(os.path.join(out, name + '.png'), images.diff_image(ia, ib))
    print('snapshots %d compared, %d differing' % (len(names), bad))
    if bad:
        ok = False
    print('RESULT ' + ('SAME' if ok else 'DIFFERENT'))
    return ok


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('a', help='папка прогона A')
    p.add_argument('b', help='папка прогона B')
    p.add_argument('--diff-dir', help='куда сложить PNG отличий снимков (A | B | отличия), по умолчанию <B>/diff')
    p.add_argument('--ignore', help='кадры от начала игры, отличия которых не считаются: "1,10-20"')
    args = p.parse_args()
    return 0 if compare(args.a, args.b, args.diff_dir, parse_ignore(args.ignore)) else 1


if __name__ == '__main__':
    sys.exit(main())
