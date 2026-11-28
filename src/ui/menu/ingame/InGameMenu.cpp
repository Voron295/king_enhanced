#include "ui/menu/ingame/InGameMenu.h"

#include "audio/MidiPlayer.h"
#include "core/GameApp.h"
#include "core/StringHelpers.h"
#include "game/ai/AiWorldStart.h" // InitGameArrays
#include "game/ai/Player.h"
#include "game/blocks/BlockBase.h"
#include "game/core/SceneElement.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskPager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/world/GameModule.h"
#include "game/world/NamedResourceStorage.h"
#include "game/world/WorldLoad.h" // ResetAiWorld
#include "graphics/GfxSurface.h"
#include "graphics/GraphicsDevice.h"
#include "graphics/Mask.h"
#include "graphics/MirrorObj.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "input/InputManager.h" // KeyEntry + gKeyEntries
#include "input/InputPoll.h"    // ReleaseUnboundKeys
#include "net/NetSession.h"
#include "ui/Locale.h"
#include "ui/menu/MainMenu.h" // gMenuMain, RestoreGraphicsForMainMenu
#include "ui/menu/MenuControls.h"
#include "ui/menu/ingame/MenuInGameMy.h"
#include "ui/menu/ingame/MenuInGamePause.h"
#include "ui/sprite/SpriteCheckbox.h"
#include "ui/sprite/SpriteContainerMenu.h"
#include "ui/sprite/SpriteScroll.h"
#include "ui/sprite/SpriteText.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// 0x6CE514 - замороженный скриншот паузы
Texture* gPauseScreenshot = nullptr;
int32 gBackF2PosX         = 0; // 0x6CED2C
int32 gBackF2PosY         = 0; // 0x6CED30
// 0x675460/0x675464 - позиция курсора при возврате (центр 640x480)
int32 gMouseX_320              = 320;
int32 gMouseY_240              = 240;
int32 gSideBarOffsetX          = 0;       // 0x6CED34
int32 gSideBarOffsetY          = 0;       // 0x6CED38
Mask* gPauseMask               = nullptr; // 0x6CED58
ScreenElement* gInGameLeftMenu = nullptr; // 0x6CED8C

// 0x50BDB0. Запомнить текущую позицию курсора, чтобы вернуть её после меню, но
// только если активный экран - игра, а не меню. Иначе в ячейках остаётся
// позиция прошлого входа.
void SaveMousePosForPause() {
    if (gTheGame == gGameApp.mInputScreen) {
        gMouseX_320 = gGameApp.mMousePosX;
        gMouseY_240 = gGameApp.mMousePosY;
    }
}

// 0x50C090. На экран снимок идёт копией кадра сцены в видеопамяти, без потери
// цвета; 16-битные пиксели текстуры нужны только миниатюре сохранения и
// читаются из копии по запросу. Без копии строки кадра переносятся как есть,
// поэтому годится только 16-битный кадр не меньше размера окна; иначе текстура
// остаётся с нулевыми пикселями.
int DoScreenshot(Texture** slot) {
    // В сетевой игре мир под меню идёт дальше: остановка одной станции
    // заморозила бы её машины у всех игроков
    if (!gNetSession.mIsOn) {
        gTheGame->SetActive();
    }
    delete *slot;
    const int32 width   = gGameApp.mWidth;
    const int32 height  = gGameApp.mHeight;
    Texture* const shot = new Texture(width, height, 2);
    *slot               = shot;

    const int allocated = shot->AllocSurface(0);
    if (gSurfaces.CopyFrameToTexture(shot)) {
        return allocated;
    }
    SurfaceLock frame;
    if (!gGraphicsDevice.LockFrame(&frame, FrameAccess::Read)) {
        return allocated;
    }
    if (frame.mBytesPerPixel != 2 || frame.mWidth < static_cast<uint32>(width) || frame.mHeight < static_cast<uint32>(height)) {
        gGraphicsDevice.UnlockFrame();
        return allocated;
    }
    const uint8* src = static_cast<const uint8*>(frame.mData);
    char* dst        = shot->mImageData;
    for (int32 y = 0; y < height; ++y) {
        memcpy(dst, src, 2 * width);
        dst += 2 * width;
        src += frame.mPitch;
    }
    gGraphicsDevice.UnlockFrame();
    // Поверхность заводится заново уже по пикселям кадра
    shot->ReleaseSurface();
    return shot->AllocSurface(0);
}

// 0x52FFC0. Обнулить `pressed` всех записей KeyEntry и значения всех осей, затем
// ReleaseUnboundKeys (после первого шага он ничего не меняет).
void ResetInGameKeyStates() {
    for (int32 i = 0; i < input::kKeyEntryCount; ++i) {
        gKeyEntries[i].pressed = 0;
    }

    for (int32 i = 0; i < 2 + input::kAxisSlotCount; ++i) {
        gMouseAxes[i].value = 0.0f;
    }

    ReleaseUnboundKeys(gKeyEntries);
}

// 0x56ADF0 - строка в пейджер игрока (без пейджера - ничего).
void ShowSomeMessageToPlayer(const char* text) {
    if (gTaskPager) {
        gTaskPager->PushMessage(text);
    }
}

// 0x5696A0 - сброс счётчика кадров пейджера (TaskPager::mDrawCounter), по которому
// Draw троттлит пересъём значений HUD и мигание: возврат из меню перезапускает
// отсчёт с нуля. gTaskPager на null не проверяется.
void ResetPagerFlag() {
    gTaskPager->mDrawCounter = 0;
}

// 0x511780 - teardown игры при выходе в главное меню.
void ResetGameInterfacesAndVars() {
    SetMasterVolumeScaled(0.0f);
    if (gMenuControls->GetEnableMusic()) {
        MidiPlayerDestroy();
    }
    gGameApp.mRootScreen->pGraphicsData->SetupViewport();
    gGameApp.mRootScreen->ClearDevice(0);
    gGameApp.mRootScreen->SwapBuffers();
    gMirrorObj.Init2();
    gTheGame->mMenuInGamePause->SetActive();
    gMenuInGameMy->SetActive();
    gTheGame->ResetRecordAndReplay();
    gTheGame->TeardownLevel();
    gTheGame->SetActive();
    gMenuMain->Preload();
    if (gNetSession.mIsOn) {
        gNetSession.Destroy();
    }
    InitGameArrays();
    ResetAiWorld();
    gTheGame->mFramePacket.Reset();
    RestoreGraphicsForMainMenu();
}

// 0x511870. Счёт за техпомощь; доплата за топливо удваивается.
double CalcRoadAssistCost(double base) {
    Vehicle* veh         = gViewerInstance->mAttachedVehicle;
    const double wear    = veh->GetTotalWear();
    const double tank    = veh->mCarData->mFuelCurve.GetUpperKnot();
    const double missing = 1.0 - veh->mCarData->mFuelCurve.GetFraction();

    double cost = wear * 5000.0 + base;

    PlayerId player = GetCurrentPlayerId();
    if (GetPlayerFlags(player) & AI_Player::kFlagDiscountedTractor) {
        player = GetCurrentPlayerId();
        cost   = GetUnpaidDiscountFee(player) + cost;
    }
    // NaN уходит в ветку "доплаты нет"
    if (missing > 0.7) {
        const double extra = (missing - 0.7) * tank;
        cost               = cost + (extra + extra);
    }
    return cost;
}

// 0x511940
void PayRoadAssist(double cost, int localeId) {
    PlayerId player = GetCurrentPlayerId();
    double money    = GetPlayerMoney(player);

    Vehicle* veh         = gViewerInstance->mAttachedVehicle;
    const double wear    = veh->GetTotalWear();
    const double tank    = veh->mCarData->mFuelCurve.GetUpperKnot();
    const double missing = 1.0 - veh->mCarData->mFuelCurve.GetFraction();

    // Модуль модели тягача: у "aa"/"tr" точка выхода из телепорта другая.
    int jumpMode           = 0;
    const char* moduleName = veh->GetEmbeddedBlock()->mModule->mModuleName;
    if (!std::strcmp(moduleName, "aa") || !std::strcmp(moduleName, "tr")) {
        jumpMode = 1;
    }

    // В ветку "не хватает" уходит только упорядоченное cost >= money
    if (cost >= money) {
        ShowSomeMessageToPlayer(GetLocaleString(kStrNotEnoughMoney));
        gViewerInstance->JumpToEvent(jumpMode); // телепорт выполняется и без оплаты
        return;
    }

    gViewerInstance->JumpToEvent(jumpMode);
    gViewerInstance->RepairAttachedVehicle((float)(wear + 0.1));
    veh->ResetMaterialCurve();
    veh->ResetBrakeDamageCurve();
    if (missing > 0.7) {
        // Бак был ниже 30% - доливают ровно до 30% ёмкости
        veh->mCarData->mFuelCurve.SetCurveFraction((float)(tank * 0.3));
    }

    money  = money - cost;
    player = GetCurrentPlayerId();
    SetPlayerMoney(player, money);

    player = GetCurrentPlayerId();
    if (GetPlayerFlags(player) & AI_Player::kFlagDiscountedTractor) {
        ShowSomeMessageToPlayer(GetLocaleString(kStrSoldUsedCar));
        player = GetCurrentPlayerId();
        // Гейта "доплата > 1" здесь нет
        ClearVehicleDiscountFlag(player);
    }

    // Строка показывается только в одиночной игре, деньги списываются и в мультиплеере
    char msg[128];
    FormatDataText(msg, GetLocaleString(localeId), static_cast<int32>(cost));
    if (!gMenuControls->GetMultiplayerMode()) {
        ShowSomeMessageToPlayer(msg);
    }
}

// Общий пролог "меню отпускает управление": снять замороженный скриншот паузы,
// вернуть игре флаги отрисовки и сбросить пейджер.
void CloseFrozenPause() {
    if (gPauseScreenshot) {
        delete gPauseScreenshot;
    }
    gPauseScreenshot = nullptr;
    gTheGame->bFlags |= ScreenElement::kScreenShown;
    ResetPagerFlag();
}

// 0x511090
Rect MakeInGameMenuRect(ScreenElement* screen) {
    const Rect win = screen->GetWinRect();

    Rect out;
    out.left   = win.left;
    out.top    = win.top + 50;
    out.right  = win.right;
    out.bottom = win.bottom;
    return out;
}

// 0x50C8D0
MenuMouse* GetCursorMask() {
    if (GetDepthModeForRes() == kResDepth15) {
        return new MenuMouse("m_15\\cursor.msk");
    }
    return new MenuMouse("m_16\\cursor.msk");
}

// 0x50DE60. Имя текстуры префиксовано каталогом режима глубины, позиция не сдвигается.
Sprite* CreateInGameMenuBtn(const char* texture, int id) {
    char name[32];
    SpriteData hover;
    SpriteData normal;
    SpriteData pressed;
    SpriteData active;
    SpriteData disabled;

    const char* dir = GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16";

    sprintf(name, "%s\\%s_a.txr", dir, texture);
    hover          = Sprite::gDefaultStateDataTmp3;
    hover.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_p.txr", dir, texture);
    normal          = Sprite::gDefaultStateDataTmp2;
    normal.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_ap.txr", dir, texture);
    pressed          = Sprite::gDefaultStateDataTmp7;
    pressed.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_ap.txr", dir, texture);
    active          = Sprite::gDefaultStateDataTmp6;
    active.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    SpriteText* btn                        = new SpriteText("", Sprite::kDrawTexture, id);
    btn->mSpriteData[Sprite::StateDefault] = normal;
    btn->mSpriteData[Sprite::StateHover]   = hover;
    btn->mSpriteData[Sprite::StateActive]  = active;
    btn->mSpriteData[Sprite::StatePressed] = pressed;

    sprintf(name, "%s\\%s_f.txr", dir, texture);
    disabled                                = Sprite::gDefaultStateDataTmp6;
    disabled.mTexture                       = NamedResourceStorage::GetByName<Texture>(name);
    btn->mSpriteData[Sprite::StateDisabled] = disabled;

    btn->UpdateRect();
    return btn;
}

void DrawFrameSnapshot(Texture* snapshot) {
    const float frameWidth  = static_cast<float>(gGameApp.mWidth);
    const float frameHeight = static_cast<float>(gGameApp.mHeight);
    const float width       = static_cast<float>(snapshot->mWidth);
    const float height      = static_cast<float>(snapshot->mHeight);
    float scale             = 1.0f;
    if (width > 0.0f && height > 0.0f && (width != frameWidth || height != frameHeight)) {
        scale = std::max(frameWidth / width, frameHeight / height);
    }
    const int32 originX = static_cast<int32>(std::lround((frameWidth - width * scale) * 0.5f));
    const int32 originY = static_cast<int32>(std::lround((frameHeight - height * scale) * 0.5f));
    const DrawTransformScope frame(scale, originX, originY);
    DrawTexture2(gGameApp.mRootScreen->pGraphicsData, 0, 0, snapshot);
}

// 0x50C1B0. Снимок кадра занимает весь кадр, поэтому рисуется вне масштаба панелей
void DrawPauseScreenshot() {
    // В сетевой игре фон меню - живой кадр
    if (gPauseScreenshot && !gNetSession.mIsOn) {
        DrawFrameSnapshot(gPauseScreenshot);
    }
}

// 0x51EC80 - общий RenderMenu семейства с фоном-скриншотом паузы.
int InGameMenuRenderBackdrop(SpriteContainerMenu* self, GfxSurface* data) {
    DrawPauseScreenshot();
    self->DrawContainer(data);
    return 1;
}

// 0x50BDE0
void PutMouseAt320x240() {
    gGameApp.SetMousePos(gMouseX_320, gMouseY_240);
}

// 0x50D7D0. Горизонтальный слайдер: 3 элемента (стрелка / "runner" / стрелка),
// маски из каталога режима глубины. hover = Tmp3(_a), pressed = Tmp2(_ap),
// normal = active = Tmp2(_p).
SpriteScroll* CreateSpriteScrollH_(const char* leftMask, const char* rightMask, int16* value, SpriteScrollCallback cb, int length) {
    char name[32];
    SpriteData hover;
    SpriteData pressed;
    SpriteData normal;

    const char* dir = GetDepthModeForRes() == kResDepth15 ? "m_15\\" : "m_16\\";

    SpriteScroll* scroll = new SpriteScroll("", 0, Sprite::kDrawMask, 1);
    scroll->RebuildLayout(100, value, cb, nullptr, length, 12, 0, 0);

    // Левая стрелка (элемент 0)
    sprintf(name, "%s%s_a.msk", dir, leftMask);
    hover       = Sprite::gDefaultStateDataTmp3;
    hover.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s%s_ap.msk", dir, leftMask);
    pressed       = Sprite::gDefaultStateDataTmp2;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s%s_p.msk", dir, leftMask);
    normal       = Sprite::gDefaultStateDataTmp2;
    normal.mMask = NamedResourceStorage::GetByName<Mask>(name);
    scroll->SetElementData(&hover, &pressed, &normal, &normal, 0);

    // Ползунок (элемент 1) - маски "runner_*"
    sprintf(name, "%srunner_a.msk", dir);
    hover       = Sprite::gDefaultStateDataTmp3;
    hover.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%srunner_ap.msk", dir);
    pressed       = Sprite::gDefaultStateDataTmp2;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%srunner_p.msk", dir);
    normal       = Sprite::gDefaultStateDataTmp2;
    normal.mMask = NamedResourceStorage::GetByName<Mask>(name);
    scroll->SetElementData(&hover, &pressed, &normal, &normal, 1);

    // Правая стрелка (элемент 2)
    sprintf(name, "%s%s_a.msk", dir, rightMask);
    hover       = Sprite::gDefaultStateDataTmp3;
    hover.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s%s_ap.msk", dir, rightMask);
    pressed       = Sprite::gDefaultStateDataTmp2;
    pressed.mMask = NamedResourceStorage::GetByName<Mask>(name);
    sprintf(name, "%s%s_p.msk", dir, rightMask);
    normal       = Sprite::gDefaultStateDataTmp2;
    normal.mMask = NamedResourceStorage::GetByName<Mask>(name);
    scroll->SetElementData(&hover, &pressed, &normal, &normal, 2);

    scroll->UpdateRect();
    return scroll;
}

// 0x50DB70. Раскраска трёх элементов уже созданного вертикального скроллера.
// Локалей две: mainData уходит в hover и normal, altData - в pressed и active,
// а потом переиспользуется под disabled.
void SetupScrollerArrowMasks(SpriteScroll* scroller, const char* topName, const char* bottomName) {
    char name[32];
    SpriteData mainData;
    SpriteData altData;

    const char* dir = GetDepthModeForRes() == kResDepth15 ? "m_15\\" : "m_16\\";

    // Верхняя стрелка (элемент 0)
    sprintf(name, "%s%s_p.txr", dir, topName);
    mainData.Copy(Sprite::gDefaultStateDataTmp3);
    mainData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s%s_ap.txr", dir, topName);
    altData.Copy(Sprite::gDefaultStateDataTmp2);
    altData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    scroller->SetElementData(&mainData, &altData, &mainData, &altData, 0);

    sprintf(name, "%s%s_f.txr", dir, topName);
    altData.Copy(Sprite::gDefaultStateDataTmp2);
    altData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    scroller->SetChildDisabledData(&altData, 0);

    // Ползунок (элемент 1) - имя всегда "mrun"
    sprintf(name, "%s%s_p.txr", dir, "mrun");
    mainData.Copy(Sprite::gDefaultStateDataTmp3);
    mainData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s%s_ap.txr", dir, "mrun");
    altData.Copy(Sprite::gDefaultStateDataTmp2);
    altData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    scroller->SetElementData(&mainData, &altData, &mainData, &altData, 1);

    sprintf(name, "%s%s_f.txr", dir, "mrun");
    altData.Copy(Sprite::gDefaultStateDataTmp2);
    altData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    scroller->SetChildDisabledData(&altData, 1);

    // Нижняя стрелка (элемент 2)
    sprintf(name, "%s%s_p.txr", dir, bottomName);
    mainData.Copy(Sprite::gDefaultStateDataTmp3);
    mainData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    sprintf(name, "%s%s_ap.txr", dir, bottomName);
    altData.Copy(Sprite::gDefaultStateDataTmp2);
    altData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    scroller->SetElementData(&mainData, &altData, &mainData, &altData, 2);

    sprintf(name, "%s%s_f.txr", dir, bottomName);
    altData.Copy(Sprite::gDefaultStateDataTmp2);
    altData.mTexture = NamedResourceStorage::GetByName<Texture>(name);
    scroller->SetChildDisabledData(&altData, 2);

    scroller->UpdateRect();
}

// 0x50D170. Чекбокс: 5 состояний (_p normal / _a hover / _pp active / _ap pressed /
// _n disabled), текстуры из каталога режима глубины; checked -> Sprite::kStateActive.
Sprite* CreateSpriteCheckbox(const char* texture, int id, bool checked) {
    char name[32];
    SpriteData hover;
    SpriteData normal;
    SpriteData active;
    SpriteData pressed;
    SpriteData disabled;

    SpriteCheckbox* box = new SpriteCheckbox("", Sprite::kDrawTexture, id);
    if (checked) {
        box->mStateFlags |= Sprite::kStateActive;
    }

    const char* dir = GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16";

    sprintf(name, "%s\\%s_a.txr", dir, texture);
    hover          = Sprite::gDefaultStateDataTmp3;
    hover.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_p.txr", dir, texture);
    normal          = Sprite::gDefaultStateDataTmp2;
    normal.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_ap.txr", dir, texture);
    pressed          = Sprite::gDefaultStateDataTmp7;
    pressed.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_pp.txr", dir, texture);
    active          = Sprite::gDefaultStateDataTmp6;
    active.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    box->mSpriteData[Sprite::StateDefault] = normal;
    box->mSpriteData[Sprite::StateHover]   = hover;
    box->mSpriteData[Sprite::StateActive]  = active;
    box->mSpriteData[Sprite::StatePressed] = pressed;

    sprintf(name, "%s\\%s_n.txr", dir, texture);
    disabled                                = Sprite::gDefaultStateDataTmp6;
    disabled.mTexture                       = NamedResourceStorage::GetByName<Texture>(name);
    box->mSpriteData[Sprite::StateDisabled] = disabled;

    box->UpdateRect();
    return box;
}

// 0x50D4A0. Те же 4 состояния, что у CreateSpriteCheckbox (_p/_a/_pp/_ap), но
// 5-е состояние - "_ok" вместо "_n" (чекбоксы группы расходников меню сервиса).
Sprite* CreateSpriteCheckbox_(const char* texture, int id, bool checked) {
    char name[32];
    SpriteData hover;
    SpriteData normal;
    SpriteData active;
    SpriteData pressed;
    SpriteData okState;

    SpriteCheckbox* box = new SpriteCheckbox("", Sprite::kDrawTexture, id);
    if (checked) {
        box->mStateFlags |= Sprite::kStateActive;
    }

    const char* dir = GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16";

    sprintf(name, "%s\\%s_a.txr", dir, texture);
    hover          = Sprite::gDefaultStateDataTmp3;
    hover.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_p.txr", dir, texture);
    normal          = Sprite::gDefaultStateDataTmp2;
    normal.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_ap.txr", dir, texture);
    pressed          = Sprite::gDefaultStateDataTmp7;
    pressed.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    sprintf(name, "%s\\%s_pp.txr", dir, texture);
    active          = Sprite::gDefaultStateDataTmp6;
    active.mTexture = NamedResourceStorage::GetByName<Texture>(name);

    box->mSpriteData[Sprite::StateDefault] = normal;
    box->mSpriteData[Sprite::StateHover]   = hover;
    box->mSpriteData[Sprite::StateActive]  = active;
    box->mSpriteData[Sprite::StatePressed] = pressed;

    sprintf(name, "%s\\%s_ok.txr", dir, texture);
    okState                                 = Sprite::gDefaultStateDataTmp6;
    okState.mTexture                        = NamedResourceStorage::GetByName<Texture>(name);
    box->mSpriteData[Sprite::StateDisabled] = okState;

    box->UpdateRect();
    return box;
}
