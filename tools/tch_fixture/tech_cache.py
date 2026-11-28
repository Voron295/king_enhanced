"""Декодер бинарного кэша техданных ".\\vehicle.tech" (King of the Road).

Кэш пишут ReadTch (голова) и LoadTchFileTechData (хвост); читают ReadTechCache
0x508090 и ReadTechAddCache 0x50A630. Раскладка сверена по дизасму и совпадает с
src/game/vehicle/TechData.h.

Формат:
    u32 pathLen | char[pathLen] путь мастер-.tch | i32 mtime мастера |
    u32 stride == 0x970 | i32 techDataCount | i32 borders[7] |
    TechData[80] (целиком, не techDataCount!) | i32 mtime x techDataCount |
    u32 stride == 0x36C | i32 techDataAddCount | i32 addBorders[7] | TechDataAdd[35]

Инструмент разработчика: .tch-исходников в поставке игры нет, поэтому фикстура для
проверки парсера восстанавливается отсюда.
"""

import struct

TECH_DATA_SIZE = 0x970
TECH_DATA_COUNT = 80
TECH_DATA_ADD_SIZE = 0x36C
TECH_DATA_ADD_COUNT = 35
CLASS_COUNT = 7

CLASS_NAMES = ("CARS", "LORRIES", "TRACTORS", "SEMI-TRAILERS", "TRAILERS", "HELICOPTERS")


def _f(buf, off, count=1):
    return list(struct.unpack_from("<%df" % count, buf, off)) if count > 1 else struct.unpack_from("<f", buf, off)[0]


def _i(buf, off, count=1):
    return list(struct.unpack_from("<%di" % count, buf, off)) if count > 1 else struct.unpack_from("<i", buf, off)[0]


def _v3(buf, off, count=1):
    vecs = [tuple(struct.unpack_from("<3f", buf, off + 12 * i)) for i in range(count)]
    return vecs if count > 1 else vecs[0]


def _s(buf, off, size):
    raw = buf[off:off + size]
    end = raw.find(b"\0")
    if end >= 0:
        raw = raw[:end]
    return raw.decode("cp1251", errors="replace")


class TechData(object):
    """Одна запись 0x970. Имена полей совпадают с TechData.h."""

    def __init__(self, buf, base):
        b, o = buf, base
        self.raw = buf[base:base + TECH_DATA_SIZE]

        self.matrix = _v3(b, o + 0x000, 4)
        self.matrix_inv = _v3(b, o + 0x030, 4)

        self.mass = _f(b, o + 0x060)
        self.rwheel = _f(b, o + 0x064)
        self.rwheel1 = _f(b, o + 0x068)
        self.tank = _f(b, o + 0x06C)
        self.fuel_time_endurance = _f(b, o + 0x070)
        self.derived_74 = _f(b, o + 0x074)
        self.derived_78 = _f(b, o + 0x078)
        self.derived_7C = _f(b, o + 0x07C)
        self.derived_80 = _f(b, o + 0x080)
        self.derived_84 = _f(b, o + 0x084)
        self.derived_88 = _f(b, o + 0x088)
        self.derived_8C = _f(b, o + 0x08C)
        self.gears_count = _i(b, o + 0x090)
        self.derived_94 = _i(b, o + 0x094)
        self.derived_98 = _i(b, o + 0x098)
        self.derived_9C = _f(b, o + 0x09C)
        self.fuel_consumption = _f(b, o + 0x0A0)
        self.derived_A4 = _f(b, o + 0x0A4)
        self.kilometrage = _f(b, o + 0x0A8)
        self.air_press_coeff = _f(b, o + 0x0AC)
        self.air_resist_coeff = _f(b, o + 0x0B0)
        self.air_side_resist_coeff = _f(b, o + 0x0B4)
        self.front_wheel_thickness = _f(b, o + 0x0B8)
        self.rear_wheel_thickness = _f(b, o + 0x0BC)
        self.maxrotmomentum = _f(b, o + 0x0C0)
        self.derived_C4 = _f(b, o + 0x0C4)
        self.breakpower = _f(b, o + 0x0C8)
        self.rear_axle_coeff = _f(b, o + 0x0CC)
        # 0xD0..0x108 - непрерывный массив 15 float: реверс, нейтраль, передачи 1..13
        self.gear_trans = _f(b, o + 0x0D0, 15)
        self.tach_with_max_power = _f(b, o + 0x10C)

        self.cargo_pick_load = _f(b, o + 0x110)
        self.body_mass = _f(b, o + 0x114)
        self.body_height = _f(b, o + 0x118)
        self.body_square = _f(b, o + 0x11C)
        self.center_of_cargo_bottom = _v3(b, o + 0x120)

        self.driving_wheels = _i(b, o + 0x12C, 8)
        self.steering_wheels = _i(b, o + 0x14C, 8)
        self.touching_road_wheels = _i(b, o + 0x16C, 8)

        self.observer_offset = _v3(b, o + 0x18C)
        self.viewer_tangent = _f(b, o + 0x198)
        self.inertia = _v3(b, o + 0x19C)
        self.rs = _v3(b, o + 0x1A8, 8)

        self.rs_all_set = _i(b, o + 0x2C8)
        self.suspension = _f(b, o + 0x2EC, 8)
        self.ks = _f(b, o + 0x30C, 8)
        self.cs = _f(b, o + 0x32C, 8)

        self.collision_radius = _f(b, o + 0x34C)
        self.collision_center = _v3(b, o + 0x350)
        self.center_mass_set = _i(b, o + 0x35C)
        self.rubber_collision_coeff = _f(b, o + 0x360)
        self.slide_collision_coeff = _f(b, o + 0x364)
        self.corner_mark_count = _i(b, o + 0x368)
        self.add_col_pnts_count = _i(b, o + 0x36C)
        self.corner_mark = _v3(b, o + 0x370, 20)
        self.add_col_pnts = _v3(b, o + 0x460, 20)
        self.body_size = _v3(b, o + 0x550)
        self.bound_max = _v3(b, o + 0x55C)
        self.bound_min = _v3(b, o + 0x568)
        self.corner_mark_w_count = _i(b, o + 0x574)
        self.corner_mark_w = _v3(b, o + 0x578, 4)
        self.collision_plane = [_f(b, o + 0x5A8 + 0x10 * i, 4) for i in range(20)]
        self.collision_plane_count = _i(b, o + 0x6E8)
        self.max_corner_dist = _f(b, o + 0x6EC)
        self.min_plane_dist = _f(b, o + 0x6F0)

        self.tv_camera_pos = _v3(b, o + 0x6F4, 5)
        self.tv_camera_pos_count = _i(b, o + 0x730)
        self.tv_camera_right_corner = _v3(b, o + 0x734)
        self.smoke_position = _v3(b, o + 0x740)
        self.smoke_direction = _v3(b, o + 0x74C)
        self.smoke_position2 = _v3(b, o + 0x758)
        self.smoke_direction2 = _v3(b, o + 0x764)
        self.flame_place = _v3(b, o + 0x770)
        self.headlight = _v3(b, o + 0x77C, 6)
        self.horse_power = _i(b, o + 0x7C4)
        self.price = _i(b, o + 0x7C8)
        self.glowwing = _i(b, o + 0x7CC)
        self.low_saddle = _v3(b, o + 0x7D0)
        self.top_saddle = _v3(b, o + 0x7DC)
        self.tow_hook = _v3(b, o + 0x7E8)
        self.coupler = _v3(b, o + 0x7F4)
        self.shift_saddle = _f(b, o + 0x800)
        self.coupler_length = _f(b, o + 0x804)
        self.speed_scale = _f(b, o + 0x808, 2)
        self.tach_scale = _f(b, o + 0x810, 2)
        self.fuel_scale = _f(b, o + 0x818)
        self.cab_r_window = _v3(b, o + 0x81C)
        self.cab_l_window = _v3(b, o + 0x828)
        self.cab_front_window = _f(b, o + 0x834, 4)
        self.drivers_neck_angles = _f(b, o + 0x844, 7)

        self.cockpit_space = _s(b, o + 0x868, 30)
        self.tech_file = _s(b, o + 0x8A4, 30)
        self.section = _s(b, o + 0x8C2, 30)
        self.section_tech = _s(b, o + 0x8E0, 30)
        self.prefix = _s(b, o + 0x8FE, 20)
        self.prefix_cab = _s(b, o + 0x912, 20)
        self.car_node = _s(b, o + 0x926, 20)
        self.tech_class = _i(b, o + 0x944)
        self.trailer_type = _i(b, o + 0x948)
        self.fara_dir0 = _v3(b, o + 0x94C)
        self.fara_dir1 = _v3(b, o + 0x958)
        self.fara_width = _v3(b, o + 0x964)

    def __repr__(self):
        return "<TechData %s [%s] class=%d mass=%g>" % (
            self.tech_file, self.section, self.tech_class, self.mass)


class TechDataAdd(object):
    """Запись "trash box" 0x36C (секции [TECH%02d])."""

    def __init__(self, buf, base):
        b, o = buf, base
        self.raw = buf[base:base + TECH_DATA_ADD_SIZE]

        self.node_name = _s(b, o + 0x000, 0x23)
        self.class_name = _s(b, o + 0x023, 0x25)
        self.matrix = _v3(b, o + 0x048, 4)
        self.matrix_inv = _v3(b, o + 0x078, 4)
        self.inertia = _v3(b, o + 0x0A8)
        self.collision_center = _v3(b, o + 0x0B4)
        self.mass = _f(b, o + 0x0C0)
        self.collision_radius = _f(b, o + 0x0C4)
        self.rubber_collision_coeff = _f(b, o + 0x0C8)
        self.corner_mark = _v3(b, o + 0x0CC, 20)
        self.body_size = _v3(b, o + 0x1BC)
        self.bound_max = _v3(b, o + 0x1C8)
        self.bound_min = _v3(b, o + 0x1D4)
        self.corner_mark_count = _i(b, o + 0x1E0)
        self.shadow_quad_count = _i(b, o + 0x1E4)
        self.shadow_quad = _v3(b, o + 0x1E8, 4)
        self.collision_plane = [_f(b, o + 0x218 + 0x10 * i, 4) for i in range(20)]
        self.collision_plane_count = _i(b, o + 0x358)
        self.max_corner_dist = _f(b, o + 0x35C)
        self.min_plane_dist = _f(b, o + 0x360)
        self.texture_bytes = _i(b, o + 0x364)
        self.circular_shadow = _i(b, o + 0x368)

    def __repr__(self):
        return "<TechDataAdd %s (%s) corners=%d planes=%d>" % (
            self.node_name, self.class_name, self.corner_mark_count, self.collision_plane_count)


class TechCache(object):
    def __init__(self, path):
        with open(path, "rb") as f:
            buf = f.read()
        self.raw = buf

        off = 0
        path_len = struct.unpack_from("<I", buf, off)[0]
        off += 4
        if path_len >= 200:
            raise ValueError("path length %d out of range" % path_len)
        self.master_path = buf[off:off + path_len].decode("cp1251")
        off += path_len
        self.master_mtime = struct.unpack_from("<i", buf, off)[0]
        off += 4

        stride = struct.unpack_from("<I", buf, off)[0]
        off += 4
        if stride != TECH_DATA_SIZE:
            raise ValueError("bad TechData stride 0x%X" % stride)
        self.count = struct.unpack_from("<i", buf, off)[0]
        off += 4
        self.class_first = list(struct.unpack_from("<%di" % CLASS_COUNT, buf, off))
        off += 4 * CLASS_COUNT

        self.records = [TechData(buf, off + i * TECH_DATA_SIZE) for i in range(TECH_DATA_COUNT)]
        off += TECH_DATA_SIZE * TECH_DATA_COUNT

        # Файл может обрываться где угодно, если писатель упал на полпути.
        available = max(0, min(self.count, (len(buf) - off) // 4))
        self.record_mtime = list(struct.unpack_from("<%di" % available, buf, off))
        off += 4 * self.count

        # Хвост (таблицу trash-box'ов) дописывает LoadTchFileTechData отдельным
        # проходом. Если он не дошёл до записи (например, упал на отсутствующей
        # qhdll.dll), в файле лежит только голова - это рабочий случай.
        self.has_tail = off + 8 <= len(buf)
        if not self.has_tail:
            self.add_count = 0
            self.add_class_first = []
            self.add_records = []
            self.tail_offset = off
            return

        add_stride = struct.unpack_from("<I", buf, off)[0]
        off += 4
        if add_stride != TECH_DATA_ADD_SIZE:
            raise ValueError("bad TechDataAdd stride 0x%X" % add_stride)
        self.add_count = struct.unpack_from("<i", buf, off)[0]
        off += 4
        self.add_class_first = list(struct.unpack_from("<%di" % CLASS_COUNT, buf, off))
        off += 4 * CLASS_COUNT

        self.add_records = [TechDataAdd(buf, off + i * TECH_DATA_ADD_SIZE)
                            for i in range(TECH_DATA_ADD_COUNT)]
        off += TECH_DATA_ADD_SIZE * TECH_DATA_ADD_COUNT
        self.tail_offset = off

    def class_of(self, index):
        """Имя класса техники по индексу записи (по таблице границ)."""
        name = None
        for i, first in enumerate(self.class_first[:len(CLASS_NAMES)]):
            if index >= first:
                name = CLASS_NAMES[i]
        return name


def main(argv):
    if len(argv) < 2:
        print("usage: tech_cache.py <vehicle.tech>")
        return 1
    cache = TechCache(argv[1])
    print("master: %r  mtime=%d" % (cache.master_path, cache.master_mtime))
    print("records: %d (таблица на %d)  границы классов: %s"
          % (cache.count, TECH_DATA_COUNT, cache.class_first))
    print("trash boxes: %d (таблица на %d)  границы: %s"
          % (cache.add_count, TECH_DATA_ADD_COUNT, cache.add_class_first))
    print("конец разобранных данных: 0x%X, размер файла 0x%X" % (cache.tail_offset, len(cache.raw)))
    print()
    for i, rec in enumerate(cache.records[:cache.count]):
        print("%3d %-14s %-24s %-12s %s" % (i, cache.class_of(i), rec.section, rec.tech_file, rec.car_node))
    print()
    for i, box in enumerate(cache.add_records[:cache.add_count]):
        print("%3d %r" % (i, box))
    return 0


if __name__ == "__main__":
    import sys
    raise SystemExit(main(sys.argv))
