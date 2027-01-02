"""Набор прогонов харнесса по сценариям и API, со сверкой с эталонным набором.

Прогоны ложатся в <runs>/<prefix>_<сценарий>_<api> (с --scales / --threads не по
умолчанию - с суффиксами _s<scale> / _t<thread>); с --ref-prefix каждый
сравнивается с одноимённым прогоном эталона. Прогоны идут по --jobs одновременно:
часы харнесса виртуальные, результат от нагрузки не зависит. Код возврата 0 - все
прогоны прошли и совпали.
"""

import argparse
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

import run

HERE = os.path.dirname(os.path.abspath(__file__))
SCENARIOS = os.path.join(HERE, 'scenarios')

# Короткое имя прогона -> файл сценария; replay идёт с записью --replay
SUITE = {
    'menus': 'menus.txt',
    'mirror': 'mirror.txt',
    'mn': 'mirror_night.txt',
    'mr': 'menu_return.txt',
    'nb': 'night_brake.txt',
    'nr': 'night_rain.txt',
    'replay': 'replay.txt',
    'sea': 'sea.txt',
    'terrain': 'terrain.txt',
    'tour': 'tour.txt',
}
# Первыми идут длинные прогоны, чтобы короткие заполняли хвост; nb - только по имени
ORDER = ('mr', 'tour', 'nr', 'mn', 'terrain', 'replay', 'sea', 'menus', 'mirror')


def default_jobs():
    return max(1, min(3, (os.cpu_count() or 2) // 4))


def make_jobs(args):
    jobs = []
    for key in args.scenarios:
        for api in args.apis:
            for thread in args.threads:
                for scale in args.scales:
                    name = '%s_%s' % (key, api)
                    if scale != '1':
                        name += '_s' + scale
                    if thread != '0':
                        name += '_t' + thread
                    jobs.append((name, key, api, scale, thread))
    return jobs


def run_job(args, job):
    name, key, api, scale, thread = job
    full = '%s_%s' % (args.prefix, name)
    cmd = [sys.executable, os.path.join(HERE, 'run.py'), '--name', full, '--script', os.path.join(SCENARIOS, SUITE[key]),
           '--api', api, '--scale', scale, '--thread', thread, '--runs-dir', args.runs_dir, '--exe', args.exe, '--timeout', str(args.timeout)]
    if key == 'replay':
        cmd += ['--replay', args.replay]
    if args.workers is not None:
        cmd += ['--workers', args.workers]
    if args.heap_fill is not None:
        cmd += ['--heap-fill', args.heap_fill]
    if args.lighting != 'forward':
        cmd += ['--lighting', args.lighting]
    if args.dev:
        cmd += ['--dev', args.dev]
    for item in args.env or []:
        cmd += ['--env', item]
    proc = subprocess.run(cmd, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = proc.stdout.decode('utf-8', errors='replace')
    ok = proc.returncode == 0
    if ok and args.ref_prefix:
        ref = os.path.join(args.runs_dir, '%s_%s' % (args.ref_prefix, name))
        if not os.path.isdir(ref):
            text += 'no reference %s\n' % ref
        else:
            text += '--- %s vs %s\n' % (os.path.basename(ref), full)
            result = subprocess.run([sys.executable, os.path.join(HERE, 'compare.py'), ref, os.path.join(args.runs_dir, full)], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            text += result.stdout.decode('utf-8', errors='replace')
            ok = result.returncode == 0
    return name, ok, text


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--prefix', required=True)
    p.add_argument('--ref-prefix')
    p.add_argument('--scenarios', nargs='+', default=list(ORDER), choices=sorted(SUITE), help='короткие имена сценариев (по умолчанию все)')
    p.add_argument('--apis', nargs='+', default=['d3d11', 'gl'])
    p.add_argument('--scales', nargs='+', default=['1'])
    p.add_argument('--threads', nargs='+', default=['0'])
    p.add_argument('--jobs', type=int, default=default_jobs(), help='прогонов одновременно (по умолчанию %(default)s)')
    p.add_argument('--replay', default='123123', help='запись для сценария replay')
    p.add_argument('--workers', help='передаётся в run.py')
    p.add_argument('--heap-fill', help='передаётся в run.py')
    p.add_argument('--lighting', default='forward', choices=('forward', 'deferred'), help='передаётся в run.py; имена прогонов от него не зависят')
    p.add_argument('--dev', help='передаётся в run.py')
    p.add_argument('--env', action='append', metavar='NAME=VALUE', help='передаётся в run.py')
    p.add_argument('--timeout', default=600, type=int, help='секунд на прогон (одновременные прогоны идут медленнее одиночных)')
    p.add_argument('--runs-dir', default=run.DEFAULT_RUNS)
    p.add_argument('--exe', default=run.DEFAULT_EXE)
    args = p.parse_args()

    jobs = make_jobs(args)
    started = time.time()
    failed = []
    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        for name, ok, text in pool.map(lambda job: run_job(args, job), jobs):
            sys.stdout.write(text)
            sys.stdout.flush()
            if not ok:
                failed.append(name)
    print('SUITE %d runs, jobs %d, %.0f s: %s' % (len(jobs), args.jobs, time.time() - started, 'OK' if not failed else 'FAILED: ' + ' '.join(failed)))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
