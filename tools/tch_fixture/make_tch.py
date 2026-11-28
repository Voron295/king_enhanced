"""Генератор .tch-фикстуры из бинарного кэша vehicle.tech.

Зачем: .tch-исходников в поставке игры нет (в truck.ini прописан `truck2.tch`,
которого не существует), поэтому парсер ReadTch 0x508390 / LoadTchFileTechData
0x50A7D0 в стоке НЕ ИСПОЛНЯЕТСЯ и портировать его вслепую нечем. Скрипт
восстанавливает исходники из кэша, после чего парсер можно прогнать и сверить
результат БИТ В БИТ: игра перепарсит .tch и запишет новый vehicle.tech, который
обязан совпасть со старым (сверка - tech_diff.py).

Пишутся только ПЕРВИЧНЫЕ ключи. Поля, которые парсер вычисляет сам (габариты,
матрицы, счётчики, расход/запас хода, выходы перф-калькулятора), не выводятся
СОЗНАТЕЛЬНО: именно их совпадение и проверяет сверка.

usage: make_tch.py <vehicle.tech> <выходная папка>
"""

import math
import os
import struct
import sys

from tech_cache import CLASS_NAMES, TechCache

# Константы преобразований - ИЗ БИНАРЯ, не выведенные арифметикой.
# ★ dbl_64DAE0 это НЕ pi/180 (0.017453292519943295), а обрезанное значение:
# подстановка "математически правильной" константы сдвинула бы все углы.
DEG2RAD = 0.017453292222222222   # dbl_64DAE0
SPEED_SCALE = 0.2777777777777778  # dbl_64D0E8 (= 1/3.6)
TACH_SCALE = 1.6666666269302368   # flt_64DAD8 (= 5/3, float)
TACH_MAX_POWER = 0.01666666753590107  # flt_64C420 (= 1/60, float)
SADDLE_SHIFT = 0.30000001192092896    # float 0.30000001, вычитается по оси gWorldUp

# Счётчик значений, для которых не нашлось записи, воспроизводящей исходный float
# точно (такие места - кандидаты на расхождение при сверке).
inexact = []


def f32(x):
    """Округление до float, как при записи в поле TechData."""
    return struct.unpack("<f", struct.pack("<f", x))[0]

# Базы номеров секций TECH%02d по категориям (номер = база + n, n с 1).
TECH_CATEGORY_BASE = (0, 30, 40, 50, 60, 80, 90, 100)

# Смещение сёдел: оригинал вычитает gWorldUp * 0.30000001 при разборе.
SADDLE_SHIFT_Z = 0.30000001


def candidates(v):
    """Записи числа от самой «человеческой» к самой точной.

    Порядок важен: исходные .tch писал человек ("1200", "0.28"), поэтому целое
    и десятичное представления пробуются раньше экспоненциального.
    """
    # Целое пробуется первым и БЕРЁТСЯ ОТ ОКРУГЛЁННОГО значения: обратный пересчёт
    # даёт 1200.0000001, а в исходнике стояло "1200" - и оно парсится в тот же double.
    rounded = round(v)
    if abs(v - rounded) < 0.5 and abs(rounded) < 1e15:
        yield "%d" % int(rounded)
    for dec in range(1, 10):
        yield "%.*f" % (dec, v)
    for digits in range(1, 12):
        yield "%.*g" % (digits, v)


def fnum(v):
    """Кратчайшая запись, которая парсится обратно в ТОТ ЖЕ float.

    В кэше лежит уже float, и печать вида 0.280000001 хоть и round-trip'ится,
    но засоряет фикстуру и не похожа на исходник.
    """
    if v == 0.0:
        # Знак нуля значим: дефолт SmokeDirection = -gWorldRight = (-1, -0, -0),
        # и нормализация его сохраняет - в кэше лежит именно -0.
        return "-0" if math.copysign(1.0, v) < 0 else "0"
    for text in candidates(v):
        if f32(float(text)) == f32(v):
            return text
    return "%.9g" % v


def fnum_inv(stored, forward, raw, what, tolerance=0.0):
    """Значение ключа для поля, которое парсер хранит преобразованным.

    Подбирается кратчайшая запись, для которой ПРЯМОЕ преобразование даёт ровно
    тот float, что лежит в кэше: иначе обратный пересчёт накапливает ошибку
    (1200 -> 20.000002 -> 1200.00011) и сверка получит ложное расхождение.
    """
    if raw == 0.0 and forward(0.0) == stored:
        return "0"
    for text in candidates(raw):
        got = forward(float(text))
        if got == stored or (tolerance and abs(got - stored) <= tolerance * max(abs(stored), 1e-30)):
            return text
    inexact.append(what)
    return "%.9g" % raw


def fvec(v):
    return " ".join(fnum(c) for c in v)


def fints(v):
    return " ".join("%d" % c for c in v)


class IniWriter(object):
    def __init__(self):
        self.lines = []

    def section(self, name):
        if self.lines:
            self.lines.append("")
        self.lines.append("[%s]" % name)

    def key(self, name, value):
        self.lines.append("%s=%s" % (name, value))

    def comment(self, text):
        self.lines.append("; " + text)

    def save(self, path):
        with open(path, "w", encoding="cp1251", newline="\r\n") as f:
            f.write("\n".join(self.lines) + "\n")


def nice_angle(radians):
    """Кратчайшая запись угла в градусах: в исходниках они круглые ("20"), а
    поворот считает x87-синус, который в Python бит-в-бит не воспроизвести."""
    degrees = radians / DEG2RAD
    for digits in range(1, 10):
        text = "%.*g" % (digits, degrees)
        if abs(float(text) - degrees) < 1e-4:
            return float(text)
    return degrees


def fara_dir_angles(dir0, dir1):
    """Обратное к преобразованию `Fara_Dir` (два угла в градусах).

    Прямое (Matrix::RotationZ 0x5AC040 + point-transform, 0x50A195..0x50A342):
        mFaraDir0 = RotZ(a0) *  gWorldFront = (-sin a0,  cos a0, 0)
        mFaraDir1 = RotZ(a1) * -gWorldFront = ( sin a1, -cos a1, 0)
    """
    if abs(dir0[2]) > 1e-5 or abs(dir1[2]) > 1e-5:
        return None
    return (nice_angle(math.atan2(-dir0[0], dir0[1])),
            nice_angle(math.atan2(dir1[0], -dir1[1])))


def explicit_gear_count(gear_trans):
    """Сколько gear_trans_coeffN было задано в файле.

    Отсутствующая передача получает `предыдущая * 5/7`, поэтому считаем с НАЧАЛА
    до первого такого продолжения: у полуприцепов уже первая передача равна
    нейтрали*5/7 = 0, то есть в файле передач нет вовсе.
    Массив: [0] реверс, [1] нейтраль (всегда 0), [2..14] передачи 1..13.
    """
    count = 0
    for i in range(2, len(gear_trans)):
        prev = gear_trans[i - 1]
        if abs(gear_trans[i] - prev * 5.0 / 7.0) <= abs(prev) * 1e-6 + 1e-9:
            break
        count += 1
    return count


def write_vehicle_section(w, rec, is_car):
    w.section(rec.section)

    w.key("prefix", rec.prefix)
    if rec.prefix_cab and rec.prefix_cab != rec.prefix:
        w.key("prefixCab", rec.prefix_cab)
    if rec.cockpit_space:
        w.key("cockpit_space", rec.cockpit_space)

    w.key("mass", fnum(rec.mass))
    w.key("CenterMassInB3D", fvec(rec.matrix[3]))
    w.key("I", fvec(rec.inertia))
    w.key("maxrotmomentum", fnum(rec.maxrotmomentum))
    w.key("breakpower", fnum(rec.breakpower))

    w.key("rwheel", fnum(rec.rwheel))
    w.key("rwheel1", fnum(rec.rwheel1))
    w.key("front_wheel_thickness", fnum(rec.front_wheel_thickness))
    w.key("rear_wheel_thickness", fnum(rec.rear_wheel_thickness))
    w.key("driving_wheels", fints(rec.driving_wheels))
    w.key("steering_wheels", fints(rec.steering_wheels))
    w.key("touching_road_wheels", fints(rec.touching_road_wheels))

    if rec.rs_all_set:
        for i in range(4):
            w.key("rs%d" % i, fvec(rec.rs[i]))
    w.key("suspension", " ".join(fnum(v) for v in rec.suspension))
    w.key("ks", " ".join(fnum(v) for v in rec.ks))
    w.key("cs", " ".join(fnum(v) for v in rec.cs))

    w.key("air_press_coeff", fnum(rec.air_press_coeff))
    w.key("air_resist_coeff", fnum(rec.air_resist_coeff))
    w.key("air_side_resist_coeff", fnum(rec.air_side_resist_coeff))

    # Двигатель/КПП. tach_with_max_power хранится умноженным на 1/60.
    w.key("tach_with_max_power",
          fnum_inv(rec.tach_with_max_power, lambda x: f32(x * TACH_MAX_POWER),
                   rec.tach_with_max_power / TACH_MAX_POWER, "%s: tach_with_max_power" % rec.section))
    w.key("rear_axle_coeff", fnum(rec.rear_axle_coeff))
    w.key("reverse_trans_coeff", fnum(rec.gear_trans[0]))
    ngears = explicit_gear_count(rec.gear_trans)
    for i in range(ngears):
        w.key("gear_trans_coeff%d" % (i + 1), fnum(rec.gear_trans[2 + i]))
    w.key("tank", fnum(rec.tank))
    # Расход: читается, делится на 10, из него считается запас хода kilometrage
    # (0xA8 = tank/расход), а ПОТОМ сам расход переопределяется как tank/kilometrage.
    # Из-за двойного округления в кэше лежит значение на ~1 ULP выше "чистого"
    # ini/10 (BMW: 0.98000008 против 0.98000002), поэтому сверяемся с допуском:
    # исходником было круглое число, и цепочка от него воспроизведётся сама.
    # ★ Ключ пишем ТОЛЬКО если значение отличается от дефолта `10*mass/1000 / 10`:
    # у большинства грузовиков его в исходнике нет вовсе (кэш хранит ровно mass/1000),
    # и явная запись внесла бы дрейф в 1 ULP через цепочку пересчёта.
    default_consumption = f32(f32(10.0 * f32(rec.mass * 0.001)) / 10.0)
    if abs(rec.fuel_consumption - default_consumption) > 5e-7 * max(abs(default_consumption), 1e-30):
        w.key("fuelConsumption",
              fnum_inv(rec.fuel_consumption, lambda x: f32(f32(x) / 10.0), rec.fuel_consumption * 10.0,
                       "%s: fuelConsumption" % rec.section, tolerance=4e-7))

    w.key("cargo_and_body_pick_load", fnum(rec.cargo_pick_load))
    w.key("body_height", fnum(rec.body_height))
    w.key("body_square", fnum(rec.body_square))
    if not is_car:
        w.key("body_mass", fnum(rec.body_mass))
        w.key("center_of_cargo_bottom", fvec(rec.center_of_cargo_bottom))

    w.key("CollisionCenter", fvec(rec.collision_center))
    w.key("CollisionRadius", fnum(rec.collision_radius))
    w.key("rubber_collision_coeff", fnum(rec.rubber_collision_coeff))
    w.key("slide_collision_coeff", fnum(rec.slide_collision_coeff))
    # Пишем ровно mCornerMarkCount точек: цикл ридера ломается на первом
    # отсутствующем ключе, поэтому большего он и не прочтёт. Заполненные слоты
    # ЗА счётчиком, которые видны в кэше, - не из .tch: их дописывает
    # InitVehicleNodes из геометрии .b3d, а ReadTch их не затирает.
    for i in range(rec.corner_mark_count):
        w.key("Corner_Mark_%d" % (i + 1), fvec(rec.corner_mark[i]))
    for i in range(rec.corner_mark_w_count):
        w.key("Corner_Mark_W%d" % (i + 1), fvec(rec.corner_mark_w[i]))
    for i in range(rec.add_col_pnts_count):
        w.key("AddColPnts%d" % i, fvec(rec.add_col_pnts[i]))
    for i in range(rec.collision_plane_count):
        w.key("CollisionPlane%d" % i, " ".join(fnum(v) for v in rec.collision_plane[i]))

    w.key("OV", fvec(rec.observer_offset))
    w.key("tangViewer",
          fnum_inv(rec.viewer_tangent, lambda x: f32(x * DEG2RAD),
                   rec.viewer_tangent / DEG2RAD, "%s: tangViewer" % rec.section))
    for i in range(rec.tv_camera_pos_count):
        w.key("tvCameraPosition%d" % (i + 1), fvec(rec.tv_camera_pos[i]))
    w.key("tvCameraRightConer", fvec(rec.tv_camera_right_corner))

    w.key("SmokePosition", fvec(rec.smoke_position))
    w.key("SmokeDirection", fvec(rec.smoke_direction))
    w.key("SmokePosition2", fvec(rec.smoke_position2))
    w.key("SmokeDirection2", fvec(rec.smoke_direction2))
    w.key("flame_place", fvec(rec.flame_place))

    for name, vec in zip(("Fara_FL", "Fara_FR", "Fara_BLs", "Fara_BRs", "Fara_BL", "Fara_BR"),
                         rec.headlight):
        w.key(name, fvec(vec))
    angles = fara_dir_angles(rec.fara_dir0, rec.fara_dir1)
    if angles:
        # ★ Нулевой угол пишем БЕЗ минуса: знак нуля здесь переворачивается
        # (dir0.x = -sin a0), а в кэше лежит -0 - его даёт именно +0 на входе.
        w.key("Fara_Dir", "%s %s" % (fnum(angles[0] or 0.0), fnum(angles[1] or 0.0)))
    else:
        w.comment("Fara_Dir: направление %s / %s не сводится к повороту вокруг Z"
                  % (rec.fara_dir0, rec.fara_dir1))
    w.key("Fara_Width", fvec(rec.fara_width))

    w.key("horse_power", "%d" % rec.horse_power)
    w.key("price", "%d" % rec.price)
    w.key("glowwing", "%d" % rec.glowwing)

    # Сёдла хранятся со сдвигом -gWorldUp*0.30000001.
    for name, vec in (("lowSaddle", rec.low_saddle), ("topSaddle", rec.top_saddle)):
        z = fnum_inv(vec[2], lambda x: f32(x - SADDLE_SHIFT), vec[2] + SADDLE_SHIFT,
                     "%s: %s.z" % (rec.section, name))
        w.key(name, "%s %s %s" % (fnum(vec[0]), fnum(vec[1]), z))
    w.key("shiftSaddle", fnum(rec.shift_saddle))
    w.key("TowHook", fvec(rec.tow_hook))
    w.key("Coupler", fvec(rec.coupler))
    w.key("CouplerLength", fnum(rec.coupler_length))
    if rec.tech_class in (3, 4):
        w.key("trailer_type", {2: "platform", 3: "tank"}.get(rec.trailer_type, "other"))

    # Приборка: SpeedScale[0] хранится /3.6, TachScale[0] - *5/3, углы - в радианах,
    # FuelScale сворачивается в одно число ([1]/[0])*deg2rad -> пишем [0] = 1.
    angle = lambda stored, what: fnum_inv(stored, lambda x: f32(x * DEG2RAD), stored / DEG2RAD,
                                          "%s: %s" % (rec.section, what))
    w.key("SpeedScale", "%s %s" % (
        fnum_inv(rec.speed_scale[0], lambda x: f32(x * SPEED_SCALE), rec.speed_scale[0] / SPEED_SCALE,
                 "%s: SpeedScale[0]" % rec.section),
        angle(rec.speed_scale[1], "SpeedScale[1]")))
    w.key("TachScale", "%s %s" % (
        fnum_inv(rec.tach_scale[0], lambda x: f32(x * TACH_SCALE), rec.tach_scale[0] / TACH_SCALE,
                 "%s: TachScale[0]" % rec.section),
        angle(rec.tach_scale[1], "TachScale[1]")))
    # FuelScale сворачивается в одно число ([1]/[0])*deg2rad -> пишем [0] = 1.
    w.key("FuelScale", "1 %s" % angle(rec.fuel_scale, "FuelScale"))
    w.key("CabRWindow", fvec(rec.cab_r_window))
    w.key("CabLWindow", fvec(rec.cab_l_window))
    w.key("CabFrontWindow", " ".join(fnum(v) for v in rec.cab_front_window))
    w.key("Drivers_neck_Angles", " ".join(fnum(v) for v in rec.drivers_neck_angles))


def write_trash_box_section(w, box, number, category):
    w.section("TECH%02d" % number)
    w.key("node", box.node_name)
    w.key("mass", fnum(box.mass))
    w.key("CenterMassInB3D", fvec(box.matrix[3]))
    w.key("CollisionCenter", fvec(box.collision_center))
    w.key("CollisionRadius", fnum(box.collision_radius))
    if category == 3:
        # У этой категории тензор берётся как есть, у прочих - пересчитывается.
        w.key("I", fvec(box.inertia))
    w.key("rubber_collision_coeff", fnum(box.rubber_collision_coeff))
    for i in range(box.corner_mark_count):
        w.key("Corner_Mark_%d" % (i + 1), fvec(box.corner_mark[i]))
    for i in range(box.collision_plane_count):
        w.key("CollisionPlane%d" % i, " ".join(fnum(v) for v in box.collision_plane[i]))
    w.key("texture_Bytes", "%d" % box.texture_bytes)
    w.key("circular_shadow", {0: "off", 1: "x", 2: "y", 3: "z"}[box.circular_shadow])


def box_category(cache, index):
    """Категория trash-box'а по таблице границ (последняя граница <= index)."""
    category = 0
    for i, first in enumerate(cache.add_class_first):
        if index >= first and i < len(TECH_CATEGORY_BASE):
            category = i
    return category


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 1
    cache = TechCache(argv[1])
    out_dir = argv[2]
    os.makedirs(out_dir, exist_ok=True)

    master_name = os.path.basename(cache.master_path.rstrip("\0").replace("\\", "/"))
    master = IniWriter()
    master.comment("Восстановлено из %s (tools/tch_fixture/make_tch.py)." % os.path.basename(argv[1]))
    master.comment("Секции классов техники + trash-box'ы TECH%02d.")

    # Мастер: перечисление машин по классам.
    per_file = {}
    for class_index, class_name in enumerate(CLASS_NAMES):
        master.section(class_name)
        number = 0
        for rec in cache.records[:cache.count]:
            if rec.tech_class != class_index:
                continue
            number += 1
            file_name = rec.tech_file.replace(".\\", "").replace("./", "")
            master.key("%dveh" % number, rec.section)
            master.key("%dtch" % number, file_name)
            per_file.setdefault(file_name, []).append(rec)

    # Мастер: секции TECH%02d, по категориям подряд.
    counters = {}
    for index, box in enumerate(cache.add_records[:cache.add_count]):
        category = box_category(cache, index)
        counters[category] = counters.get(category, 0) + 1
        write_trash_box_section(master, box, TECH_CATEGORY_BASE[category] + counters[category], category)

    master.save(os.path.join(out_dir, master_name))
    print("%-14s %d машин, %d trash-box'ов" % (master_name, cache.count, cache.add_count))

    # Пофайловые .tch с секциями машин.
    cars_end = cache.class_first[1] if len(cache.class_first) > 1 else cache.count
    for file_name, records in per_file.items():
        w = IniWriter()
        w.comment("Восстановлено из %s." % os.path.basename(argv[1]))
        for rec in records:
            is_car = cache.records.index(rec) < cars_end
            write_vehicle_section(w, rec, is_car)
        w.save(os.path.join(out_dir, file_name))
        print("%-14s %d секций: %s" % (file_name, len(records),
                                       ", ".join(r.section for r in records)))

    if inexact:
        print("\n★ %d значений записаны приближённо (кандидаты на расхождение при сверке):"
              % len(inexact))
        for what in inexact[:20]:
            print("   %s" % what)
    else:
        print("\nВсе преобразованные значения воспроизводят исходный float точно.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
