"""Побайтовая сверка двух vehicle.tech с раскладкой различий по полям.

Так проверяется и фикстура, и порт парсера:
  1) кладём сгенерированные .tch в папку игры, удаляем vehicle.tech, запускаем -
     бинарный ReadTch перепарсит их и запишет новый кэш;
  2) tech_diff.py old.tech new.tech - расхождения показывают, где фикстура
     разошлась с оригиналом (её и правим, пока не станет чисто);
  3) после порта ReadTch повторяем прогон: теперь любое расхождение - баг ПОРТА.

Игнорируются заведомо разные поля заголовка: путь мастера и метки времени.

usage: tech_diff.py <старый vehicle.tech> <новый vehicle.tech> [-v]
"""

import struct
import sys

from tech_cache import TECH_DATA_SIZE, TECH_DATA_ADD_SIZE, TechCache

# (смещение, число элементов, вид, имя). Вид: f - float, i - int, s - строка.
TECH_DATA_FIELDS = [
    (0x000, 12, "f", "mMatrix"), (0x030, 12, "f", "mMatrixInv"),
    (0x060, 1, "f", "mMass"), (0x064, 1, "f", "mWheelRadius"), (0x068, 1, "f", "mWheelRadius1"),
    (0x06C, 1, "f", "mFuelTank"), (0x070, 1, "f", "mFuelTimeEndurance"),
    (0x074, 7, "f", "field_74..8C (перф-калькулятор)"),
    (0x090, 1, "i", "mGearsCount"), (0x094, 2, "i", "field_94/98"), (0x09C, 1, "f", "field_9C"),
    (0x0A0, 1, "f", "mFuelConsumption"), (0x0A4, 1, "f", "field_A4"), (0x0A8, 1, "f", "mKilometrage"),
    (0x0AC, 3, "f", "аэродинамика"), (0x0B8, 2, "f", "толщина колёс"),
    (0x0C0, 1, "f", "mMaxRotMomentum"), (0x0C4, 1, "f", "field_C4"),
    (0x0C8, 1, "f", "mBrakePower"), (0x0CC, 1, "f", "mRearAxleCoeff"),
    (0x0D0, 15, "f", "передачи (реверс/нейтраль/1..13)"), (0x10C, 1, "f", "mTachWithMaxPower"),
    (0x110, 1, "f", "mCargoPickLoad"), (0x114, 1, "f", "mBodyMass"),
    (0x118, 1, "f", "mBodyHeight"), (0x11C, 1, "f", "mBodySquare"),
    (0x120, 3, "f", "mCargoBottomCenter"),
    (0x12C, 8, "i", "mDrivingWheels"), (0x14C, 8, "i", "mSteeringWheels"),
    (0x16C, 8, "i", "mTouchingRoadWheels"),
    (0x18C, 3, "f", "mObserverOffset"), (0x198, 1, "f", "mViewerTangent"),
    (0x19C, 3, "f", "mInertia"), (0x1A8, 24, "f", "mRs[8]"),
    (0x208, 24, "f", "field_208[8]"), (0x268, 24, "f", "field_268[8]"),
    (0x2C8, 1, "i", "mRsAllSet"), (0x2CC, 8, "f", "field_2CC"),
    (0x2EC, 8, "f", "mSuspension"), (0x30C, 8, "f", "mKs"), (0x32C, 8, "f", "mCs"),
    (0x34C, 1, "f", "mCollisionRadius"), (0x350, 3, "f", "mCollisionCenter"),
    (0x35C, 1, "i", "mCenterMassSet"), (0x360, 1, "f", "mRubberCollisionCoeff"),
    (0x364, 1, "f", "mSlideCollisionCoeff"),
    (0x368, 1, "i", "mCornerMarkCount"), (0x36C, 1, "i", "mAddColPntsCount"),
    (0x370, 60, "f", "mCornerMark[20]"), (0x460, 60, "f", "mAddColPnts[20]"),
    (0x550, 3, "f", "габариты кузова"), (0x55C, 3, "f", "mBoundMax"), (0x568, 3, "f", "mBoundMin"),
    (0x574, 1, "i", "mCornerMarkWCount"), (0x578, 12, "f", "mCornerMarkW[4]"),
    (0x5A8, 80, "f", "mCollisionPlane[20][4]"), (0x6E8, 1, "i", "mCollisionPlaneCount"),
    (0x6EC, 1, "f", "mMaxCornerDist"), (0x6F0, 1, "f", "mMinPlaneDist"),
    (0x6F4, 15, "f", "mTvCameraPos[5]"), (0x730, 1, "i", "mTvCameraPosCount"),
    (0x734, 3, "f", "mTvCameraRightCorner"),
    (0x740, 3, "f", "mSmokePos"), (0x74C, 3, "f", "mSmokeDir"),
    (0x758, 3, "f", "mSmokePos2"), (0x764, 3, "f", "mSmokeDir2"),
    (0x770, 3, "f", "mFlamePlace"), (0x77C, 18, "f", "mHeadlight[6]"),
    (0x7C4, 1, "i", "mHorsePower"), (0x7C8, 1, "i", "mPrice"), (0x7CC, 1, "i", "mGlowwing"),
    (0x7D0, 3, "f", "mLowSaddle"), (0x7DC, 3, "f", "mTopSaddle"),
    (0x7E8, 3, "f", "mTowHook"), (0x7F4, 3, "f", "mCoupler"),
    (0x800, 1, "f", "mShiftSaddle"), (0x804, 1, "f", "mCouplerLength"),
    (0x808, 2, "f", "SpeedScale"), (0x810, 2, "f", "TachScale"), (0x818, 1, "f", "mFuelScale"),
    (0x81C, 3, "f", "mCabRWindow"), (0x828, 3, "f", "mCabLWindow"),
    (0x834, 4, "f", "mCabFrontWindow"), (0x844, 7, "f", "mDriversNeckAngles"),
    (0x860, 2, "i", "mNumWheels/field_864"), (0x868, 30, "s", "mCockpitSpace"),
    (0x886, 30, "s", "gap886"),
    (0x8A4, 30, "s", "mTechFile"), (0x8C2, 30, "s", "mSection"), (0x8E0, 30, "s", "mSectionTech"),
    (0x8FE, 20, "s", "mResourcePrefix"), (0x912, 20, "s", "mResourcePrefixCab"),
    (0x926, 20, "s", "mCarNode"), (0x93A, 10, "s", "gap93A"),
    (0x944, 1, "i", "mTechClass"), (0x948, 1, "i", "mTrailerType"),
    (0x94C, 3, "f", "mFaraDir0"), (0x958, 3, "f", "mFaraDir1"), (0x964, 3, "f", "mFaraWidth"),
]

TECH_DATA_ADD_FIELDS = [
    (0x000, 0x23, "s", "mNodeName"), (0x023, 0x25, "s", "mClassName"),
    (0x048, 12, "f", "mMatrix"), (0x078, 12, "f", "mMatrixInv"),
    (0x0A8, 3, "f", "mInertia"), (0x0B4, 3, "f", "mCollisionCenter"),
    (0x0C0, 1, "f", "mMass"), (0x0C4, 1, "f", "mCollisionRadius"),
    (0x0C8, 1, "f", "mRubberCollisionCoeff"), (0x0CC, 60, "f", "mCornerMark[20]"),
    (0x1BC, 3, "f", "mBodySize"), (0x1C8, 3, "f", "mBoundMax"), (0x1D4, 3, "f", "mBoundMin"),
    (0x1E0, 1, "i", "mCornerMarkCount"), (0x1E4, 1, "i", "mShadowQuadCount"),
    (0x1E8, 12, "f", "mShadowQuad[4]"), (0x218, 80, "f", "mCollisionPlane[20][4]"),
    (0x358, 1, "i", "mCollisionPlaneCount"), (0x35C, 1, "f", "mMaxCornerDist"),
    (0x360, 1, "f", "mMinPlaneDist"), (0x364, 1, "i", "mTextureBytes"),
    (0x368, 1, "i", "mCircularShadow"),
]


def field_at(fields, offset):
    for start, count, kind, name in fields:
        size = count if kind == "s" else count * 4
        if start <= offset < start + size:
            index = (offset - start) // (1 if kind == "s" else 4)
            return name, kind, index
    return "?", "i", 0


def show(kind, raw):
    if kind == "f":
        return "%.9g" % struct.unpack("<f", raw)[0]
    if kind == "s":
        return repr(raw)
    return str(struct.unpack("<i", raw)[0])


def is_from_b3d(offset, corner_count):
    """Поля, которые пишет НЕ парсер, а InitVehicleNodes из геометрии .b3d.

    Через .tch они не воспроизводимы, поэтому при сверке фикстуры глушатся:
      - `mRs[mNumWheels]` и дальше (0x1D8..0x207) - седло со сдвигом по z;
      - `field_208` (0x208..0x267) - узлы колёс сверх mNumWheels;
      - слоты `mCornerMark` ЗА счётчиком - точки контакта колёс.
    """
    if 0x1D8 <= offset < 0x268:
        return True
    if 0x370 + 12 * corner_count <= offset < 0x460:
        return True
    return False


def diff_record(old, new, fields, verbose, corner_count=None):
    """Возвращает список различий (имя поля -> сколько слов разошлось)."""
    diffs = {}
    for off in range(0, len(old), 4):
        a, b = old[off:off + 4], new[off:off + 4]
        if a == b:
            continue
        if corner_count is not None and is_from_b3d(off, corner_count):
            diffs.setdefault("__b3d__", []).append(None)
            continue
        name, kind, index = field_at(fields, off)
        entry = diffs.setdefault(name, [])
        if verbose or len(entry) < 3:
            entry.append("    0x%03X [%d] %s -> %s" % (off, index, show(kind, a), show(kind, b)))
        else:
            entry.append(None)
    return diffs


def main(argv):
    args = [a for a in argv[1:] if not a.startswith("-")]
    verbose = "-v" in argv
    show_all = "--all" in argv  # не глушить поля, приходящие из .b3d
    if len(args) < 2:
        print(__doc__)
        return 1

    old, new = TechCache(args[0]), TechCache(args[1])
    problems = 0

    if old.count != new.count:
        print("★ число записей: %d -> %d" % (old.count, new.count))
        problems += 1
    if old.class_first != new.class_first:
        print("★ границы классов: %s -> %s" % (old.class_first, new.class_first))
        problems += 1
    if not (old.has_tail and new.has_tail):
        print("· хвост (trash-box'ы) есть только в %s - сверяем одну голову"
              % ("старом" if old.has_tail else "новом" if new.has_tail else "ни одном файле"))
    if old.has_tail and new.has_tail and old.add_count != new.add_count:
        print("★ число trash-box'ов: %d -> %d" % (old.add_count, new.add_count))
        problems += 1
    if old.has_tail and new.has_tail and old.add_class_first != new.add_class_first:
        print("★ границы категорий: %s -> %s" % (old.add_class_first, new.add_class_first))
        problems += 1

    b3d_words = 0
    for i in range(min(old.count, new.count)):
        a, b = old.records[i], new.records[i]
        if a.raw == b.raw:
            continue
        corner_count = None if show_all else a.corner_mark_count
        record_diffs = diff_record(a.raw, b.raw, TECH_DATA_FIELDS, verbose, corner_count)
        b3d_words += len(record_diffs.pop("__b3d__", []))
        if not record_diffs:
            continue
        problems += 1
        print("\n[%d] %s (%s)" % (i, a.section, a.tech_file))
        for name, lines in record_diffs.items():
            shown = [l for l in lines if l]
            print("  %s: расходится слов %d" % (name, len(lines)))
            for line in shown:
                print(line)

    for i in range(min(old.add_count, new.add_count)):
        a, b = old.add_records[i], new.add_records[i]
        if a.raw == b.raw:
            continue
        problems += 1
        print("\nTRASH[%d] %s (%s)" % (i, a.node_name, a.class_name))
        for name, lines in diff_record(a.raw, b.raw, TECH_DATA_ADD_FIELDS, verbose).items():
            shown = [l for l in lines if l]
            print("  %s: расходится слов %d" % (name, len(lines)))
            for line in shown:
                print(line)

    if b3d_words:
        print("\n· заглушено слов из .b3d-полей: %d (mRs[4..], field_208, хвост mCornerMark;"
              " показать - ключ --all)" % b3d_words)
    print("\n%s" % ("ВСЁ СОВПАЛО (кроме пути и меток времени - они игнорируются)"
                    if not problems else "★ различий: %d" % problems))
    return 0 if not problems else 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
