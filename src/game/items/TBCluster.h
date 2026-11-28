#pragma once
#include "core/common.h"

class BlockBase;
class OvlBase;

// _TBCluster - учёт ссылок на разделяемый ресурс придорожного объекта, по одному на
// LOD. Не полиморфен, живёт подобъектом-членом TrashBox::mCluster.

// Строка таблицы 0x6CEDB8: по одной на запись techDataAdd, страйд 11 dword.
// Индекс LOD 0..4 не выходит за свою половину строки.
struct TBClusterSlotRow {
    OvlBase* mObj[5]; // +0x00 - кластер ресурсов LOD'а (0 = не загружен)
    int32 mRefs[5];   // +0x14 - сколько _TBCluster держат этот LOD
    // +0x28 - узел-"case" модели придорожного объекта (TrashBoxWear::ProcessColPoint
    // отдаёт его в SetCaseSwitch).
    BlockBase* mCaseNode;
};

inline TBClusterSlotRow gTBClusterRows[35] = {}; // 0x6CEDB8

class TBCluster {
public:
    // 0x00 - выбранный LOD. Конструктор ищет его циклом, но условие цикла от счётчика
    // не зависит, поэтому поле всегда 0.
    int32 mLod {};
    // 0x04 - индекс записи gTechDataAdd
    int32 mTechId;
    // 0x08 - объект гостевой (создан по сети/реплею), а не хозяйский
    int32 mGuest;
    // 0x0C - адресат сообщений о LOD: MovingItem::mNetMessageId владельца, его
    // кладёт TrashBox::InitFromTechData.
    int32 mOwnerNetId {-1};

    // 0x52ADB0
    TBCluster(int32 techId, int32 guest);
    TBCluster(const TBCluster&)            = delete;
    TBCluster& operator=(const TBCluster&) = delete;

    // 0x52AF20
    ~TBCluster();

    // 0x52AE40 - смена LOD: отпустить ссылку на старый, у хозяйского кластера разослать
    // новый LOD, взять ссылку на новый. При lod == mLod, lod вне 0..4 или пустом
    // ресурсе - ничего.
    void SetLod(int32 lod);

    // 0x52AFB0 - разослать состояние кластера: блок 0x78 {mOwnerNetId, 0x0D, mode} и
    // при mode == 1 ещё mLod.
    void SendLodState(int32 mode);
};

// 0x52ACB0 - перезаполнить gTBClusterRows на старте сессии: ресурсы LOD'ов по именам
// "<узел>_car_cl" / "<узел><k+1>_car_cl", нулевые счётчики ссылок и узел-"case" из
// дерева "hit_<узел>".
void ReloadTBClusterResources();
