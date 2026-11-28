#include "game/economy/VehicleOrders.h"

#include "game/economy/Restable.h" // kVehicleSystemCount
#include "net/InetDataRead.h"
#include "net/InetDataWrite.h"

// id - позиция записи в реестре техники gEVehicles; VehicleId() = "техники нет"
// (приём из потока). mCoeffs - 19 копий {mId=0, mCoeff=1.0}, mOrders пуст.
VehicleOrders::VehicleOrders(VehicleId id)
    : mId(id) {
    VehCoeff proto;
    proto.mId    = 0;
    proto.mCoeff = 1.0;
    mCoeffs.assign(kVehicleSystemCount, proto);
}

// Порядок в потоке: mId, mId ещё раз, mVrId, число коэффициентов и они
// сами, число заказов и они сами, mFlags. Счётчики - знаковые int32.
void VehicleOrders::WriteInetData(std::vector<char>* out) {
    InetWriteRaw(*out, mId);
    InetWriteRaw(*out, mId); // второй раз - так в формате
    InetWriteRaw(*out, mVrId);

    const int32 coeffCount = static_cast<int32>(mCoeffs.size());
    InetWriteRaw(*out, coeffCount);
    for (int32 i = 0; i < coeffCount; ++i) {
        mCoeffs[static_cast<size_t>(i)].WriteInetData(out);
    }

    const int32 orderCount = static_cast<int32>(mOrders.size());
    InetWriteRaw(*out, orderCount);
    for (int32 i = 0; i < orderCount; ++i) {
        mOrders[static_cast<size_t>(i)].WriteInetData(out);
    }

    InetWriteRaw(*out, mFlags);
}

// Вектор заказов: счётчик и count раз "пустой DeliveryOrder -> прочитать из
// потока -> push_back".
static void ReadOrdersVector(char** data, std::vector<DeliveryOrder>* dest) {
    const uint32 count = InetReadCount(data, 112);

    dest->clear();
    dest->reserve(count);

    for (uint32 i = count; i != 0; --i) {
        DeliveryOrder tmp;
        tmp.ReadInetData(data);
        dest->push_back(tmp);
    }
}

// Порядок в потоке зеркалит WriteInetData. После чтения таблица коэффициентов
// приводится к kVehicleSystemCount элементам: недостающие - {mId = 0, mCoeff =
// 1.0}, лишние отбрасываются.
void VehicleOrders::ReadInetData(char** data) {
    InetReadRaw(data, &mId);
    InetReadRaw(data, &mId); // второй раз - так в формате
    InetReadRaw(data, &mVrId);

    const uint32 coeffCount = InetReadCount(data, 12);

    mCoeffs.clear();
    mCoeffs.reserve(coeffCount);

    for (uint32 i = coeffCount; i != 0; --i) {
        VehCoeff tmp;
        tmp.mId    = 0;
        tmp.mCoeff = 1.0;
        tmp.ReadInetData(data);
        mCoeffs.push_back(tmp);
    }

    if (mCoeffs.size() > kVehicleSystemCount) {
        mCoeffs.resize(kVehicleSystemCount);
    }
    while (mCoeffs.size() < kVehicleSystemCount) {
        VehCoeff proto {};
        proto.mCoeff = 1.0;
        mCoeffs.push_back(proto);
    }

    ReadOrdersVector(data, &mOrders);

    InetReadRaw(data, &mFlags);
}
