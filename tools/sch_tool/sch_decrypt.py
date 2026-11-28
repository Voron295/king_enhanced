"""
Дешифровка .sch-конфигов King of the Road (King 8.2).

Порт нашего же нативного кода: src/game/scheme/SchemeFilePort.cpp
(Ran3Seed / ProbeHeader / FillIfEmpty), волна L.2 - CONFIRMED в игре.

Формат: файл, начинающийся с ASCII-магии "SDTE", зашифрован потоковым XOR'ом
с кейстримом субтрактивного ГСЧ Кнута ("ran3", 55-элементная таблица).
Шифротекст идёт сразу за магией; кейстрим непрерывен по всему остатку файла.
Файл без магии - обычный текст, отдаётся как есть.

★ Две тонкости, из-за которых наивный ran3 НЕ подойдёт:
  - king.exe опускает MBIG-wrap классического ran3 (никаких `if (mj < 0) mj += MBIG`),
    вся арифметика - просто int32 с переполнением;
  - индекс перестановки в seed-цикле лагает на шаг: последовательность
    (21*k) % 55 начинается с k=0, т.е. первым пишется table[0], а не table[21].

Использование:
    python sch_decrypt.py <файл|каталог> [-o OUTDIR] [--stdout]

Без -o/--stdout рядом с исходником кладётся <имя>.txt.
"""

import argparse
import os
import sys

MAGIC = b"SDTE"
SDTE_SEED = 23728        # dword_67150C, ставится header-probe 0x4B5690
CTOR_SEED = 161803398    # начальный seed ctor'а порта 0x4B5BE0 (для .sch не нужен)

_MASK = 0xFFFFFFFF


def _to_int32(value):
    value &= _MASK
    return value - 0x100000000 if value >= 0x80000000 else value


class Ran3:
    """Субтрактивный ГСЧ king.exe. Дословный порт Ran3Seed + шага из FillIfEmpty."""

    def __init__(self, seed):
        self.table = [0] * 55
        self.table[54] = _to_int32(seed)

        mj = _to_int32(seed)
        mk = 1
        cursor = 0
        for i in range(0, 0x46E, 0x15):
            idx = cursor % 55
            self.table[idx] = mk
            t = _to_int32(mj - mk)
            cursor = i + 0x15
            mj = self.table[idx]   # == mk
            mk = t

        for _ in range(4):
            for j in range(55):
                self.table[j] = _to_int32(self.table[j] - self.table[(j + 31) % 55])

        self.inext = 0
        self.inextp = 31

    def next_byte(self):
        """Один шаг; наружу идёт младший байт обновлённого элемента таблицы."""
        self.inext = (self.inext + 1) % 55
        self.inextp = (self.inextp + 1) % 55
        self.table[self.inext] = _to_int32(self.table[self.inext] - self.table[self.inextp])
        return self.table[self.inext] & 0xFF


def decrypt_bytes(data):
    """Расшифровать содержимое .sch. Незашифрованный файл возвращается как есть."""
    if not data.startswith(MAGIC):
        return data
    rng = Ran3(SDTE_SEED)
    return bytes(b ^ rng.next_byte() for b in data[len(MAGIC):])


def decrypt_file(path):
    with open(path, "rb") as f:
        return decrypt_bytes(f.read())


def _looks_like_scheme(text):
    """Грубая проверка успеха: расшифрованный конфиг - текст со скобками.
    Отображаемые имена в русской локализации идут в cp1251, поэтому байты
    >= 0x80 считаем допустимыми; ловим именно мусор из управляющих символов."""
    if not text:
        return False
    head = text[:4096]
    junk = sum(1 for b in head if b < 9 or 13 < b < 32)
    return junk / float(len(head)) < 0.02 and b"(" in head


def _collect(target):
    if os.path.isdir(target):
        out = []
        for root, _dirs, files in os.walk(target):
            for name in files:
                if name.lower().endswith(".sch"):
                    out.append(os.path.join(root, name))
        return sorted(out)
    return [target]


def main(argv=None):
    ap = argparse.ArgumentParser(description="Дешифровка .sch-конфигов King of the Road")
    ap.add_argument("target", help="файл .sch или каталог для обхода")
    ap.add_argument("-o", "--outdir", help="каталог для результатов (по умолчанию рядом)")
    ap.add_argument("--stdout", action="store_true", help="печатать в stdout, не писать файлы")
    args = ap.parse_args(argv)

    paths = _collect(args.target)
    if not paths:
        print("нет .sch по указанному пути", file=sys.stderr)
        return 1

    if args.outdir:
        os.makedirs(args.outdir, exist_ok=True)

    failures = 0
    for path in paths:
        text = decrypt_file(path)
        ok = _looks_like_scheme(text)
        if not ok:
            failures += 1

        if args.stdout:
            sys.stdout.write("=== %s%s\n" % (path, "" if ok else "   [ПОХОЖЕ, НЕ РАСШИФРОВАЛОСЬ]"))
            sys.stdout.write(text.decode("cp1251", errors="replace"))
            sys.stdout.write("\n")
        else:
            name = os.path.splitext(os.path.basename(path))[0] + ".txt"
            dest = os.path.join(args.outdir or os.path.dirname(path) or ".", name)
            with open(dest, "wb") as f:
                f.write(text)
            print("%s -> %s%s" % (path, dest, "" if ok else "   [ПОХОЖЕ, НЕ РАСШИФРОВАЛОСЬ]"))

    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
