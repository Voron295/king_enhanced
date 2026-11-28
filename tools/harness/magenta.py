"""Разбор прогона с пурпурной заливкой начала кадра (run.py --magenta).

Первое за кадр открытие цели сцены заливается пурпурным вместо чёрного, поэтому
пурпурные пиксели итогового кадра - то, что кадр не перерисовал. Скрипт печатает
диапазоны таких кадров, их размер и рамку, очистки цвета игрой на этих кадрах
(журнал clr) и сохраняет рядом с mag_*.png подсвеченные PNG: пурпурное -
зелёным поверх затемнённого кадра.
"""

import argparse
import collections
import glob
import os
import re
import sys

import images

IMG = re.compile(r'img (\d+) g(\d+) hw \S+ d3 (\d+) d2 (\d+) mag (\d+)(?: bbox (\S+))?')
CLR = re.compile(r'clr (\d+) g(\d+) C (\d+) F (\d+) R (\d+) area ([\d.]+)%(.*)')
RECT = re.compile(r' (\w+)\[(-?\d+),(-?\d+),(-?\d+),(-?\d+) #([0-9A-F]+)\]')


def highlight(path):
    image = images.read_image(path)
    rgb = bytearray(len(image.rgb))
    count = 0
    for i in range(0, len(image.rgb), 3):
        r, g, b = image.rgb[i], image.rgb[i + 1], image.rgb[i + 2]
        if r == 255 and g == 0 and b == 255:
            rgb[i + 1] = 255
            count += 1
        else:
            rgb[i], rgb[i + 1], rgb[i + 2] = r // 3, g // 3, b // 3
    images.write_png(path[:-4] + '_hl.png', images.Image(image.width, image.height, bytes(rgb)))
    return count


def analyze(run_dir, max_ranges, no_png):
    frames = []
    clears = {}
    for line in open(os.path.join(run_dir, 'harness.log'), encoding='utf-8', errors='replace'):
        m = IMG.match(line)
        if m:
            frame, game, d3, d2, mag = map(int, m.groups()[:5])
            frames.append((frame, game, d3, d2, mag, m.group(6)))
            continue
        m = CLR.match(line)
        if m:
            clears[int(m.group(1))] = m

    print('=====', run_dir)
    magenta = [f for f in frames if f[4]]
    print('frames %d, with magenta %d' % (len(frames), len(magenta)))
    spans = []
    for f in magenta:
        if spans and f[0] == spans[-1][-1][0] + 1:
            spans[-1].append(f)
        else:
            spans.append([f])
    for span in spans[:max_ranges]:
        first, last = span[0], span[-1]
        where = 'g%d-g%d' % (first[1], last[1]) if first[1] else 'frames %d-%d (before game)' % (first[0], last[0])
        print('  %-28s %4d frames, max %7d px, bbox %s' % (where, len(span), max(f[4] for f in span), first[5]))
        kinds = collections.Counter()
        for f in span:
            m = clears.get(f[0])
            if m:
                for rect in RECT.findall(m.group(7)):
                    kinds[rect] += 1
        for rect, n in kinds.most_common(3):
            print('      clear %s[%s,%s,%s,%s #%s] x%d' % (rect + (n,)))
    if len(spans) > max_ranges:
        print('  ... %d more ranges' % (len(spans) - max_ranges))

    if clears:
        no_clear_3d = sum(1 for f in frames if f[2] > 0 and f[0] in clears and clears[f[0]].group(3) == clears[f[0]].group(4) == clears[f[0]].group(5) == '0')
        print('3D frames without any color clear: %d' % no_clear_3d)

    if not no_png:
        for path in sorted(p for p in glob.glob(os.path.join(run_dir, 'mag_*.png')) if not p.endswith('_hl.png')):
            print('  %s: %d magenta px -> %s' % (os.path.basename(path), highlight(path), os.path.basename(path)[:-4] + '_hl.png'))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('runs', nargs='+', help='папки прогонов')
    p.add_argument('--max-ranges', type=int, default=40)
    p.add_argument('--no-png', action='store_true', help='не писать подсвеченные PNG')
    args = p.parse_args()
    for run_dir in args.runs:
        analyze(run_dir, args.max_ranges, args.no_png)
    return 0


if __name__ == '__main__':
    sys.exit(main())
