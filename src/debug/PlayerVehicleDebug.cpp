#include "game/ai/Player.h"

#include "core/GameApp.h"
#include "core/Log.h"
#include "debug/DebugPanel.h"
#include "game/ai/EVehicle.h"
#include "game/core/BackgroundModuleLoad.h"
#include "game/core/TheGame.h"
#include "game/economy/Merchandise.h"
#include "game/economy/OrderInfo.h"
#include "game/economy/Service.h"
#include "game/economy/VehCoeff.h"
#include "game/economy/VehicleOrders.h"
#include "game/items/MovingBox.h"
#include "game/ovl/OvlBase.h"
#include "game/tasks/TaskTvCameraMonitor.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Tractor.h"
#include "game/vehicle/Trailer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/VehicleList.h"
#include "game/vehicle/VehicleNodes.h"
#include "game/vehicle/carv/AbsSettings.h"
#include "game/vehicle/carv/CarVBase.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/vehicle/wear/VehicleStateRecord.h"
#include "game/vrstate/ModuleRegistry.h"
#include "game/vrstate/VrStateMod.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/CollisionQuery.h"
#include "graphics/MirrorObj.h"
#include "input/TriggerSettings.h"
#include "io/FilePath.h"
#include "math/EngineAxes.h"
#include "net/NetSession.h"
#include "platform/Joystick.h"
#include "third_party/imgui/imgui.h"
#include "ui/menu/MenuControls.h"
#include "ui/menu/PlayerProfile.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr int32 kSystemCount   = 19;
constexpr int32 kColorSlots    = static_cast<int32>(ARRAY_SIZE(gVehicleNodes[0].mCarClassRes));
constexpr double kOrdersPeriod = 0.5; // с, пересбор списка заказов
const ImVec4 kColorWarn(1.0f, 0.45f, 0.35f, 1.0f);

const char* const kClassNames[] = {"легковая", "грузовик", "тягач", "полуприцеп", "прицеп", "вертолёт"};

const char* const kSystemNames[kSystemCount] = {
    "Форсированный двигатель",
    "Присадка к маслу",
    "ABS",
    "Регулируемая подвеска",
    "Тормоза",
    "Моторный тормоз",
    "Усиленное шасси",
    "Бронестекло",
    "Навигатор",
    "Шины",
    "Сканер груза",
    "Гудок",
    "Противопожарная система",
    "Дополнительный бак",
    "Топливо",
    "Антирадар",
    "Краска-невидимка",
    "Защита фар",
    "Шноркель",
};

struct TechRow {
    std::string mEconomyName; // первое имя из evehicles.sch, UTF-8
    int32 mVariants {};       // сколько записей evehicles.sch на эту технику
};

struct OrderRow {
    std::string mMerch;
    std::string mTown;
    double mCount {};
    double mWeight {};
    double mVolume {};
};

std::vector<TechRow> sTechRows;
size_t sTechRowsEconomySize = static_cast<size_t>(-1);
int32 sTechRowsCount        = -1;
char sFilter[64]            = {};
int32 sSelectedTech         = -1;
int32 sPendingTech          = -1;
std::string sStatus;

std::vector<OrderRow> sOrders;
double sOrdersTime = -1.0;

const char* ClassName(int32 techClass) {
    return techClass >= 0 && techClass < static_cast<int32>(ARRAY_SIZE(kClassNames)) ? kClassNames[techClass] : "?";
}

std::string FromGame(const char* text) {
    return text ? FilePath::GameToUtf8(text) : std::string();
}

std::string FromGame(const std::vector<char>& text) {
    return text.empty() ? std::string() : FilePath::GameToUtf8(text.data());
}

bool ContainsNoCase(const std::string& text, const char* needle) {
    if (!needle[0]) {
        return true;
    }
    const size_t n = std::strlen(needle);
    for (size_t i = 0; i + n <= text.size(); ++i) {
        size_t k = 0;
        while (k < n && std::tolower(static_cast<uint8>(text[i + k])) == std::tolower(static_cast<uint8>(needle[k]))) {
            ++k;
        }
        if (k == n) {
            return true;
        }
    }
    return false;
}

void RefreshTechRows() {
    if (sTechRowsCount == gTechDataCount && sTechRowsEconomySize == gEVehicles.size()) {
        return;
    }
    sTechRowsCount       = gTechDataCount;
    sTechRowsEconomySize = gEVehicles.size();
    sTechRows.assign(static_cast<size_t>(gTechDataCount > 0 ? gTechDataCount : 0), TechRow {});
    for (const EVehicle* ev : gEVehicles) {
        if (!ev || ev->mTechIndex < 0 || ev->mTechIndex >= gTechDataCount) {
            continue;
        }
        TechRow& row = sTechRows[static_cast<size_t>(ev->mTechIndex)];
        if (row.mVariants++ == 0) {
            row.mEconomyName = FromGame(ev->mDisplayName);
        }
    }
}

// Окраска для новой техники: прежняя, если у новой есть её ресурс, иначе первая найденная; -1 - ресурсов нет
int32 PickColorSlot(int32 tech, int32 preferred) {
    const VehicleNodes& nodes = gVehicleNodes[tech];
    if (preferred >= 0 && preferred < kColorSlots && nodes.mCarClassRes[preferred]) {
        return preferred;
    }
    for (int32 i = 0; i < kColorSlots; ++i) {
        if (nodes.mCarClassRes[i]) {
            return i;
        }
    }
    return -1;
}

// Причина, по которой техника не может быть машиной игрока; nullptr - может
const char* TechBlocker(int32 tech) {
    if (tech < 0 || tech >= gTechDataCount) {
        return "нет такой техники";
    }
    // Класс - по границам таблицы: по ним фабрика выбирает подтип машины
    const int32 techClass = TechClassOfRecord(tech);
    if (techClass != kTechClassCars && techClass != kTechClassLorries && techClass != kTechClassTractors) {
        return "прицепы и вертолёты не бывают машиной игрока";
    }
    const VehicleNodes& nodes = gVehicleNodes[tech];
    if (!nodes.mCarNode) {
        return "нет модели в .b3d";
    }
    if (!nodes.mCabNode) {
        return "нет кабины";
    }
    if (PickColorSlot(tech, 0) < 0) {
        return "нет ресурсов окраски";
    }
    return nullptr;
}

Vehicle* PlayerVehicle() {
    return gTheGame && gViewerInstance ? gViewerInstance->mAttachedVehicle : nullptr;
}

Trailer* TrailerOf(Vehicle* veh) {
    return veh->GetTowRole() == Vehicle::kTowTractor ? static_cast<Tractor*>(veh)->mTrailer : nullptr;
}

// Запись реестра машины игрока, если камера на ней; иначе nullptr
VrStateObj* PlayerRecord(Vehicle* veh, PlayerId player) {
    if (player == gPlayersPool.end() || veh->mVrIndex != player->mVrId) {
        return nullptr;
    }
    VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(veh->mVrIndex);
    if (!obj || obj->mSpawned != veh || obj->mId / VrStateObj::kIdClassStride != VrStateObj::kClassVehicle || obj->mPayloadSize != static_cast<int32>(sizeof(VehicleStateRecord))) {
        return nullptr;
    }
    return obj;
}

// Причина, по которой пересадка сейчас невозможна; nullptr - можно
const char* SwapBlocker() {
    Vehicle* const veh = PlayerVehicle();
    if (!veh) {
        return "нет заезда";
    }
    if (gMenuControls->GetMultiplayerMode() != 0 || gNetSession.mIsOn) {
        return "только в одиночной игре";
    }
    if (gMenuControls->GetRecordPlayState() != kRecordOff) {
        return "недоступно при записи и воспроизведении заезда";
    }
    if (gGameApp.mInputScreen != gTheGame || gGameApp.mGamePause || gTheGame->mExitToMenuPending || gTheGame->mSessionEndPending) {
        return "только в заезде, без меню и паузы";
    }
    const PlayerId player = GetCurrentPlayerId();
    if (player == gPlayersPool.end()) {
        return "нет игрока";
    }
    if (GetPlayerFlags(player) & AI_Player::kFlagRacing) {
        return "недоступно в гонке";
    }
    if (!veh->mCarData) {
        return "у машины нет физики";
    }
    if (!PlayerRecord(veh, player)) {
        return "камера не на машине своей записи игрока";
    }
    if (TrailerOf(veh)) {
        return "сначала отцепите полуприцеп";
    }
    return nullptr;
}

// Освободить бюджет под запись obj выгрузкой машин с головы списка
void FreeBudgetFor(VrStateObj* obj) {
    ModuleRegistry& reg = gTheGame->mModuleRegistry;
    while (reg.mMemBudget < obj->mMemSize && gVehicleListHead) {
        const ListItem* const head = gVehicleListHead;
        UnloadVrModule(VehicleFromLink(gVehicleListHead)->mVrIndex);
        if (gVehicleListHead == head) {
            break;
        }
    }
}

// Запись с техникой techAndClass: бюджет и подгрузка. false - машина не появилась
bool SpawnRecordAs(VrStateObj* obj, int32 techAndClass) {
    const int32 tech    = techAndClass % VrStateObj::kIdClassStride;
    const int32 slot    = techAndClass / VrStateObj::kIdClassStride;
    OvlBase* const res  = gVehicleNodes[tech].mCarClassRes[slot];
    auto* const desc    = static_cast<VehicleStateRecord*>(obj->mPayload);
    desc->mTechAndClass = techAndClass;
    obj->mMemSize       = res ? res->GetCpuSize() : 0;
    FreeBudgetFor(obj);
    LoadVrModuleByBudget(obj->mId);
    return obj->mSpawned != nullptr;
}

// Пересадка: запись машины игрока получает новую технику, машина выгружается и подгружается
// заново на той же позе; износ и топливо переносятся долями из снимка
void SwapPlayerVehicle(int32 tech) {
    if (const char* reason = SwapBlocker()) {
        sStatus = std::string("Пересадка отменена: ") + reason;
        return;
    }
    if (const char* reason = TechBlocker(tech)) {
        sStatus = std::string("Пересадка отменена: ") + reason;
        return;
    }
    TheGame* const game = gTheGame;
    if (game->mBackgroundLoader) {
        game->mBackgroundLoader->CompletePending();
    }
    Vehicle* const previous     = gViewerInstance->mAttachedVehicle;
    const int32 vrId            = previous->mVrIndex;
    const int32 headlightMode   = previous->mHeadlightMode;
    const int32 previousTechRec = static_cast<VehicleStateRecord*>(game->mModuleRegistry.GetById(vrId)->mPayload)->mTechAndClass;

    // Поза и комната записи игрока обновляются только здесь: деструктор машины игрока их не пишет
    SyncVehiclesToStateObjects();
    ResetCollisionTreeCaches();
    gViewerInstance->DetachVehicle();
    UnloadVrModule(vrId);

    // Деструктор машины переложил запись в новый блок памяти
    VrStateObj* const obj = game->mModuleRegistry.GetById(vrId);
    if (obj->mSpawned) {
        gViewerInstance->AttachVehicle(previous);
        sStatus = "Пересадка отменена: машина игрока не выгрузилась";
        return;
    }
    const int32 slot = PickColorSlot(tech, previousTechRec / VrStateObj::kIdClassStride);
    bool spawned     = SpawnRecordAs(obj, tech + VrStateObj::kIdClassStride * slot);
    if (!spawned && !SpawnRecordAs(obj, previousTechRec)) {
        LogError("Debug vehicle swap: player vehicle not restored", obj->mModule ? obj->mModule->mName : nullptr);
    }

    Vehicle* const veh = static_cast<Vehicle*>(obj->mSpawned);
    // Машина игрока при создании получает скорость игрока вдоль дороги; здесь она ставится на месте
    veh->GetTask()->SetV(&gZeroVector, nullptr);
    veh->GetTask()->SetIW(&gZeroVector, nullptr);
    gViewerInstance->AttachVehicle(veh);
    gMirrorObj.UpdateVehicleRoom(veh);
    veh->mHeadlightMode = headlightMode;
    ApplyOrderCargoToVehicle();
    gEnvRefreshTick = game->mTaskManager.mTickCount;

    char text[160];
    if (spawned) {
        std::snprintf(text, sizeof(text), "Пересадка: #%d %s, окраска %d", tech, gTechData[tech].mCarNode, slot);
    } else {
        std::snprintf(text, sizeof(text), "Техника #%d не подгрузилась (бюджет или модуль), машина возвращена", tech);
    }
    sStatus = text;
}

void RefreshOrders(PlayerId player) {
    const double now = ImGui::GetTime();
    if (sOrdersTime >= 0.0 && now - sOrdersTime < kOrdersPeriod) {
        return;
    }
    sOrdersTime = now;
    sOrders.clear();
    OrderInfo order;
    MerchandiseProperties props {};
    for (int32 i = 0; GetOrderInfo(player, i, &order) == 0; ++i) {
        GetMerchandiseProperties(order.mMerchId, &props);
        OrderRow row;
        row.mMerch  = FromGame(order.mMerchName);
        row.mTown   = FromGame(order.mDestTownName);
        row.mCount  = order.mCount;
        row.mWeight = props.mUnitWeight * order.mCount;
        row.mVolume = props.mUnitVolume * order.mCount;
        sOrders.push_back(std::move(row));
    }
}

// Сегмент кривой, который ApplyPlayerUpgradesToVehicle ставит по системе; nullptr - кривой у системы нет
const ResponseCurve* CurveOfSystem(Vehicle* veh, int32 system) {
    CarVBase* const car = veh->mCarData;
    switch (system) {
        case kSystemForcedEngine:
            return &car->mRotMomentumCurve;
        case kSystemOilAdditive:
            return &car->mTorqueScaleCurve;
        case kSystemAbs:
            return &veh->mResponseCurves[Vehicle::kCurveAbs];
        case kSystemAdjustableSuspension:
            return &veh->mResponseCurves[Vehicle::kCurveSuspension];
        case kSystemBrakes:
            return &car->mBrakeDamageCurve;
        case kSystemEngineBrake:
            return &car->mDragThrottleCurve;
        case kSystemReinforcedChassis:
            return &veh->mResponseCurves[Vehicle::kCurveReinforcedChassis];
        case kSystemBulletproofGlass:
            return &veh->mResponseCurves[Vehicle::kCurveBulletproofGlass];
        case kSystemTires:
            return &car->mMaterialCurve;
        case kSystemHorn:
            return &veh->mResponseCurves[Vehicle::kCurveHorn];
        case kSystemFireProtection:
            return &veh->mResponseCurves[Vehicle::kCurveExtinguisher];
        case kSystemExtraTank:
            return &car->mFuelCurve;
        case kSystemAntiRadar:
            return &veh->mResponseCurves[Vehicle::kCurveAntiRadar];
        case kSystemHeadlightProtection:
            return &veh->mResponseCurves[Vehicle::kCurveHeadlightProtection];
        default:
            return nullptr;
    }
}

int32 ExpectedSegment(int32 system, int32 id) {
    if (system == kSystemTires) {
        return id == kTiresHighway || id == kTiresOffRoad ? id : kTiresRegular;
    }
    return id;
}

void DrawTechLine(const char* title, int32 tech, int32 colorSlot) {
    if (tech < 0 || tech >= gTechDataCount) {
        ImGui::Text("%s: #%d (вне таблицы)", title, tech);
        return;
    }
    const TechData& td = gTechData[tech];
    ImGui::Text("%s: #%d %s, префикс %s, %s, окраска %d", title, tech, td.mCarNode, td.mResourcePrefix, ClassName(TechClassOfRecord(tech)), colorSlot);
}

void DrawCurrentVehicle(Vehicle* veh, PlayerId player) {
    ImGui::SeparatorText("Текущая машина");
    DrawTechLine("Техника", veh->mTechId, veh->mCarClassSlot);
    if (player != gPlayersPool.end() && player->mTractorOrders && player->mTractorOrders->mId != VehicleId()) {
        const EVehicle* const ev = gEVehicles[player->mTractorOrders->mId];
        ImGui::Text("Техника игрока в экономике: %s, tech #%d", FromGame(ev->mDisplayName).c_str(), ev->mTechIndex);
        if (ev->mTechIndex != veh->mTechId) {
            ImGui::SameLine();
            ImGui::TextColored(kColorWarn, "не совпадает с машиной");
            ImGui::SetItemTooltip("Экономика (цены, совместимые полуприцепы, меню) знает технику игрока по evehicles.sch; пересадка из панели её не меняет");
        }
    }

    const int32 playerVr = player != gPlayersPool.end() ? player->mVrId : -1;
    ImGui::Text("Запись ИИ-мира: машина %d, игрок %d", veh->mVrIndex, playerVr);
    if (const VrStateObj* const obj = gTheGame->mModuleRegistry.GetById(veh->mVrIndex)) {
        ImGui::SameLine();
        ImGui::TextDisabled("модуль %s, память %d, остаток бюджета %d", obj->mModule ? obj->mModule->mName : "-", obj->mMemSize, gTheGame->mModuleRegistry.mMemBudget);
        if (obj->mPayloadSize == static_cast<int32>(sizeof(VehicleStateRecord))) {
            const auto* const desc = static_cast<const VehicleStateRecord*>(obj->mPayload);
            ImGui::TextDisabled("В записи: техника %d, окраска %d, комната %.32s", desc->mTechAndClass % VrStateObj::kIdClassStride, desc->mTechAndClass / VrStateObj::kIdClassStride, desc->mRoomName);
        }
    }

    if (Trailer* const trailer = TrailerOf(veh)) {
        DrawTechLine("Полуприцеп", trailer->mTechId, trailer->mCarClassSlot);
        ImGui::SameLine();
        ImGui::TextDisabled("запись %d", trailer->mVrIndex);
    } else {
        ImGui::TextUnformatted(veh->GetTowRole() == Vehicle::kTowTractor ? "Полуприцеп: нет" : "Полуприцеп: не тягач");
    }

    if (CarVBase* const car = veh->mCarData) {
        const ResponseCurve& fuel = car->mFuelCurve;
        ImGui::Text("Топливо: %.1f из %.1f л (%.0f%%), вариант бака %d", fuel.Interp(), fuel.GetUpperKnot(), fuel.GetFraction() * 100.0, fuel.mIndex);
    } else {
        ImGui::TextDisabled("Топливо: у машины нет физики");
    }
    ImGui::Text("Износ: %.3f", veh->GetTotalWear());
    ImGui::SetItemTooltip("Сумма износа машины (у тягача - с полуприцепом); от 0.9 заезд кончается");
    const ResponseCurve& extinguisher = veh->mResponseCurves[Vehicle::kCurveExtinguisher];
    if (extinguisher.mIndex) {
        ImGui::Text("Огнетушитель: зарядов %.0f из %.0f", extinguisher.Interp(), extinguisher.GetUpperKnot());
    } else {
        ImGui::TextUnformatted("Огнетушитель: не установлен");
    }
}

void DrawUpgrades(Vehicle* veh, PlayerId player) {
    ImGui::SeparatorText("Улучшения");
    VehCoeff systems[kSystemCount];
    if (player == gPlayersPool.end() || GetVehicleSystemsState(player, systems) != 0) {
        ImGui::TextDisabled("У игрока нет техники в экономике");
        return;
    }
    if (!veh->mCarData) {
        ImGui::TextDisabled("У машины нет физики");
        return;
    }
    const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersV | ImGuiTableFlags_SizingFixedFit;
    if (!ImGui::BeginTable("##upgrades", 4, flags)) {
        return;
    }
    const float em = ImGui::GetFontSize();
    ImGui::TableSetupColumn("Система", ImGuiTableColumnFlags_WidthFixed, em * 12.0f);
    ImGui::TableSetupColumn("mId", ImGuiTableColumnFlags_WidthFixed, em * 3.0f);
    ImGui::TableSetupColumn("mCoeff", ImGuiTableColumnFlags_WidthFixed, em * 4.0f);
    ImGui::TableSetupColumn("На машине", ImGuiTableColumnFlags_WidthFixed, em * 8.0f);
    ImGui::TableHeadersRow();
    for (int32 i = 0; i < kSystemCount; ++i) {
        const ResponseCurve* const curve = CurveOfSystem(veh, i);
        const bool mismatch              = curve && curve->mIndex != ExpectedSegment(i, systems[i].mId);
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted(kSystemNames[i]);
        ImGui::TableSetColumnIndex(1);
        ImGui::Text("%d", systems[i].mId);
        ImGui::TableSetColumnIndex(2);
        ImGui::Text("%.2f", systems[i].mCoeff);
        ImGui::TableSetColumnIndex(3);
        if (!curve) {
            ImGui::TextDisabled("-");
        } else if (mismatch) {
            ImGui::TextColored(kColorWarn, "%d из %d", curve->mIndex, curve->mSegmentCount);
            ImGui::SetItemTooltip("Сегмент кривой на машине расходится с системой игрока");
        } else {
            ImGui::Text("%d из %d", curve->mIndex, curve->mSegmentCount);
        }
    }
    ImGui::EndTable();
}

void DrawCargo(Vehicle* veh, PlayerId player) {
    ImGui::SeparatorText("Груз");
    if (player == gPlayersPool.end()) {
        ImGui::TextDisabled("Нет игрока");
        return;
    }
    RefreshOrders(player);
    double weight = 0.0;
    double volume = 0.0;
    if (sOrders.empty()) {
        ImGui::TextDisabled("Заказов нет");
    } else {
        const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersV | ImGuiTableFlags_SizingFixedFit;
        if (ImGui::BeginTable("##orders", 5, flags)) {
            const float em = ImGui::GetFontSize();
            ImGui::TableSetupColumn("Товар", ImGuiTableColumnFlags_WidthFixed, em * 10.0f);
            ImGui::TableSetupColumn("Кол-во", ImGuiTableColumnFlags_WidthFixed, em * 4.0f);
            ImGui::TableSetupColumn("Масса", ImGuiTableColumnFlags_WidthFixed, em * 4.0f);
            ImGui::TableSetupColumn("Объём", ImGuiTableColumnFlags_WidthFixed, em * 4.0f);
            ImGui::TableSetupColumn("Куда", ImGuiTableColumnFlags_WidthFixed, em * 10.0f);
            ImGui::TableHeadersRow();
            for (const OrderRow& row : sOrders) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::TextUnformatted(row.mMerch.c_str());
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%.1f", row.mCount);
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%.2f", row.mWeight);
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%.2f", row.mVolume);
                ImGui::TableSetColumnIndex(4);
                ImGui::TextUnformatted(row.mTown.c_str());
                weight += row.mWeight;
                volume += row.mVolume;
            }
            ImGui::EndTable();
        }
    }
    ImGui::Text("По заказам: масса %.2f, объём %.2f", weight, volume);
    ImGui::Text("На машине: масса %.2f из %.2f, объём %.2f из %.2f", veh->GetCargoMass(), veh->GetCargoPickLoadCur(), veh->GetCargoVolume(), veh->GetCargoVolumeCapacity());
    ImGui::SetItemTooltip("Что положил на машину перенос груза (ApplyTrainCargoTransfer); у тягача - на полуприцеп. -1 - у машины нет данных о грузе");
}

bool TechMatchesFilter(int32 tech) {
    const TechData& td = gTechData[tech];
    return ContainsNoCase(td.mCarNode, sFilter) || ContainsNoCase(td.mResourcePrefix, sFilter) || ContainsNoCase(sTechRows[static_cast<size_t>(tech)].mEconomyName, sFilter) ||
           ContainsNoCase(ClassName(TechClassOfRecord(tech)), sFilter);
}

void DrawTechList(Vehicle* current) {
    ImGui::SeparatorText("Пересадка");
    RefreshTechRows();
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.0f);
    ImGui::InputTextWithHint("##techFilter", "Фильтр по имени, префиксу, классу", sFilter, sizeof(sFilter));

    const ImGuiTableFlags flags = ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersV | ImGuiTableFlags_SizingFixedFit;
    const float height          = ImGui::GetTextLineHeightWithSpacing() * 14.0f;
    if (ImGui::BeginTable("##tech", 5, flags, ImVec2(0.0f, height))) {
        const float em = ImGui::GetFontSize();
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, em * 2.0f);
        ImGui::TableSetupColumn("Узел", ImGuiTableColumnFlags_WidthFixed, em * 8.0f);
        ImGui::TableSetupColumn("Префикс", ImGuiTableColumnFlags_WidthFixed, em * 7.0f);
        ImGui::TableSetupColumn("Класс", ImGuiTableColumnFlags_WidthFixed, em * 6.0f);
        ImGui::TableSetupColumn("В экономике", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        for (int32 tech = 0; tech < gTechDataCount; ++tech) {
            if (!TechMatchesFilter(tech)) {
                continue;
            }
            const TechData& td     = gTechData[tech];
            const TechRow& row     = sTechRows[static_cast<size_t>(tech)];
            const char* const lock = TechBlocker(tech);
            char label[16];
            std::snprintf(label, sizeof(label), "%d%s", tech, current && current->mTechId == tech ? "*" : "");
            ImGui::PushID(tech);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            if (lock) {
                ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            }
            if (ImGui::Selectable(label, sSelectedTech == tech, ImGuiSelectableFlags_SpanAllColumns)) {
                sSelectedTech = tech;
            }
            if (lock) {
                ImGui::SetItemTooltip("%s", lock);
            }
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(td.mCarNode);
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(td.mResourcePrefix);
            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(ClassName(TechClassOfRecord(tech)));
            ImGui::TableSetColumnIndex(4);
            if (row.mVariants > 1) {
                ImGui::Text("%s (+%d)", row.mEconomyName.c_str(), row.mVariants - 1);
            } else {
                ImGui::TextUnformatted(row.mEconomyName.c_str());
            }
            if (lock) {
                ImGui::PopStyleColor();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    const char* reason = SwapBlocker();
    if (!reason) {
        reason = sSelectedTech < 0 ? "выберите технику" : TechBlocker(sSelectedTech);
    }
    if (!reason && current && current->mTechId == sSelectedTech) {
        reason = "это текущая техника";
    }
    if (!reason && sPendingTech >= 0) {
        reason = "пересадка уже запрошена";
    }
    ImGui::BeginDisabled(reason != nullptr);
    if (ImGui::Button("Пересесть")) {
        sPendingTech = sSelectedTech;
    }
    ImGui::EndDisabled();
    ImGui::SetItemTooltip("Машина игрока заменяется выбранной техникой на том же месте; износ, топливо, улучшения и груз переносятся. Смена попадает в сохранение");
    if (reason) {
        ImGui::SameLine();
        ImGui::TextDisabled("%s", reason);
    }
    if (!sStatus.empty()) {
        ImGui::TextUnformatted(sStatus.c_str());
    }
}

} // namespace

void DrawPlayerVehicleSection() {
    ImGui::SeparatorText("ABS");
    gAbsSettings.DrawUi();
    ImGui::SeparatorText("Курки DualSense");
    ImGui::TextDisabled("%s", platform::JoystickHasAdaptiveTriggers() ? "Геймпад выбран, команды принимает" : "DualSense не выбран или команды не проходят");
    gTriggerSettings.DrawUi();
    Vehicle* const veh = PlayerVehicle();
    if (!veh) {
        ImGui::TextDisabled("Нет заезда");
        sOrdersTime = -1.0;
        return;
    }
    const PlayerId player = GetCurrentPlayerId();
    DrawCurrentVehicle(veh, player);
    DrawUpgrades(veh, player);
    DrawCargo(veh, player);
    DrawTechList(veh);
}

void RunPlayerVehicleRequest() {
    if (sPendingTech < 0) {
        return;
    }
    const int32 tech = sPendingTech;
    sPendingTech     = -1;
    sOrdersTime      = -1.0;
    SwapPlayerVehicle(tech);
}
