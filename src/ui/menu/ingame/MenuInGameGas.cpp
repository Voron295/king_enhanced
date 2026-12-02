#include "ui/menu/ingame/MenuInGameGas.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "game/ai/Player.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskPager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/carv/Car_V.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/sprite/SpriteContainer.h"
#include "ui/sprite/SpriteScroll.h"

#include <cmath>
#include <cstdio>
#include <new>

// 0x569690 - шрифт-иконки цифровых табло: поле задачи-пейджера
static Font* GetPagerIconFont() {
    return gTaskPager->mIconFont;
}
// 0x433540 - цена литра в точке мира: ~2.0 у города, растёт с удалением.
// Усечение до целого даёт ступеньку в 0.1.
static double GetFuelPricePerLiter(const Vector3& pos) {
    const double dist = DistanceToNearestCityAnchor(pos.x, pos.y, pos.z);
    return (double)(long)((dist * 0.00025 + 1.0) * 20.0 + 1.0 - 1.0) * 0.1;
}

// Общий шаблон трёх цифровых табло: "%04d.%01d" от double (дробная часть - тоже
// через усечение), сдвиг символов в шрифтовую матрицу (+0x80) и вывод с
// выравниванием по правому краю (176 от левого сайдбара).
// Буфер 8 байт: значение >= 10000 его переполняет.
static void DrawGaugeNumber(GfxSurface* surface, Font* font, double value, int y) {
    const int whole = (long)value;
    const int frac  = (long)((value - (double)whole) * 10.0);

    char text[8];
    std::sprintf(text, "%04d.%01d", whole, frac);
    for (char* p = text; *p; ++p) {
        *p = (char)(*p + 0x80);
    }

    const int len = font->GetProportionalTextLen(text);
    DrawMenuText(surface, gSideBarOffsetX - len + 176, y, font, text, 0, 0);
}

// 0x5201D0. Подложка BackGas + внутренний контейнер: кнопки отмена/оплата,
// чекбокс "полный бак", ползунок целевого уровня. Позиция - по левому сайдбару.
MenuInGameGas::MenuInGameGas(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    SetCursors(GetCursorMask());

    // внешний контейнер-подложка "MENU"(4) с текстурой BackGas во всех состояниях
    SpriteContainer* backdrop      = new SpriteContainer("MENU", Sprite::kDrawTexture);
    gDefaultStateDataTmp4.mTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackGas.txr" : "m_16\\BackGas.txr");
    backdrop->mSpriteData[StateDefault] = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateHover]   = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StateActive]  = gDefaultStateDataTmp4;
    backdrop->mSpriteData[StatePressed] = gDefaultStateDataTmp4;

    // внутренний контейнер "MENU"(0): кнопки + чекбокс + ползунок
    SpriteContainer* inner = new SpriteContainer("MENU", 0);

    Sprite* cancelBtn = CreateInGameMenuBtn("gascanc", kBtnCancel);
    inner->AddChild(cancelBtn);
    cancelBtn->mRect.right += 123 - cancelBtn->mRect.left;
    cancelBtn->mRect.bottom = 755 - cancelBtn->mRect.top + cancelBtn->mRect.bottom;
    cancelBtn->mRect.left   = 123;
    cancelBtn->mRect.top    = 755;

    Sprite* payBtn = CreateInGameMenuBtn("gaspay", kBtnPay);
    inner->AddChild(payBtn);
    payBtn->mRect.right += 52 - payBtn->mRect.left;
    payBtn->mRect.bottom = 755 - payBtn->mRect.top + payBtn->mRect.bottom;
    payBtn->mRect.left   = 52;
    payBtn->mRect.top    = 755;

    mGasFullCheckbox = CreateSpriteCheckbox("gasfull", kBtnFullTankOn, false);
    inner->AddChild(mGasFullCheckbox);
    mGasFullCheckbox->mRect.right += 175 - mGasFullCheckbox->mRect.left;
    mGasFullCheckbox->mRect.bottom = 655 - mGasFullCheckbox->mRect.top + mGasFullCheckbox->mRect.bottom;
    mGasFullCheckbox->mRect.left   = 175;
    mGasFullCheckbox->mRect.top    = 655;

    // ползунок целевого уровня бака (без масок стрелок, cb нет) - пишет mFillPercent
    SpriteScroll* fillSlider = CreateSpriteScrollH_(nullptr, nullptr, &mFillPercent, nullptr, 155);
    inner->AddChild(fillSlider);
    fillSlider->SetSpriteId(kScrollFill);
    fillSlider->mRect.right += 25 - fillSlider->mRect.left;
    fillSlider->mRect.bottom = 655 - fillSlider->mRect.top + fillSlider->mRect.bottom;
    fillSlider->mRect.left   = 25;
    fillSlider->mRect.top    = 655;

    backdrop->AddChild(inner);
    backdrop->RecalcBoundsFromContent();

    // Позиция подложки по левому сайдбару
    backdrop->mRect.right += gSideBarOffsetX - backdrop->mRect.left;
    backdrop->mRect.bottom += gSideBarOffsetY - backdrop->mRect.top;
    backdrop->mRect.left = gSideBarOffsetX;
    backdrop->mRect.top  = gSideBarOffsetY;

    mParent->AddChild(backdrop);
}

// 0x520530. Снимок топлива из кривой, подготовка
// cab-состояния (нейтральная посадка), сброс ввода.
void MenuInGameGas::Preload() {
    SaveMousePosForPause();
    ScreenElement::Preload();

    CarVBase* car = gViewerInstance->mAttachedVehicle->mCarData;
    mTankCapacity = car->mFuelCurve.GetUpperKnot();
    mFuelCurrent  = car->mFuelCurve.GetFraction() * mTankCapacity;
    mRefuelAmount = 0.0;
    mFuelPumped   = 0.0;
    mFillPercent  = static_cast<int16>(
        static_cast<long>(mFuelCurrent * 100.0 / mTankCapacity));
    mGasFullCheckbox->mStateFlags &= ~Sprite::kStateActive;

    car->mCabState.mSeatMode      = 0;
    car->mCabState.mBrakeInput    = 0.5f;
    car->mCabState.mThrottleInput = 0.0f;
    car->mCabState.mThrottleKey   = 0;
    car->mCabState.mBrakeKey      = 1;
    car->mCabState.mShiftCommand  = CarVCabState::kShiftNeutral;
    ResetInGameKeyStates();
    joySendFFBCommand(4);
}

// 0x520C10. ESC -> выход из меню обратно в игру.
int MenuInGameGas::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);
    if (data->id != platform::kEvKeyDown || data->keyPressed != platform::kKeyEscape) {
        return ScreenSprite::ProcessEvents(data);
    }
    SetActive();
    gTheGame->Preload();
    joySendFFBCommand(8);
    gViewerInstance->mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
    return 1;
}

// 0x520690. Датчик уровня бака, три цифровых табло (стоимость налитого / литры /
// цена литра), ёмкость и остаток к наливу, плюс покадровая анимация налива,
// которая по завершении пишет бак, списывает деньги и выходит в игру.
int MenuInGameGas::RenderMenu(GfxSurface* data) {
    Font* iconFont = GetPagerIconFont();

    // Полоса датчика: ширина пропорциональна (налито + было) / ёмкость. Правая
    // и нижняя границы включаются
    Rect gauge;
    gauge.left   = gSideBarOffsetX + 40;
    gauge.right  = (long)((mFuelPumped + mFuelCurrent) * 121.0 / mTankCapacity + (double)gauge.left) + 1;
    gauge.top    = gSideBarOffsetY + 645;
    gauge.bottom = gauge.top + 10;

    DrawContainer(data);
    DrawFillRect(pGraphicsData, gauge, SurfaceColor::Index(5));

    Matrix posMatrix  = gViewerInstance->mAttachedVehicle->GetTaskPosMatrix();
    const Vector3 pos = posMatrix.pos;

    DrawGaugeNumber(pGraphicsData, iconFont, GetFuelPricePerLiter(pos) * mFuelPumped,
        gSideBarOffsetY + 493); // стоимость налитого
    DrawGaugeNumber(pGraphicsData, iconFont, mFuelPumped,
        gSideBarOffsetY + 543); // налито литров
    DrawGaugeNumber(pGraphicsData, iconFont, GetFuelPricePerLiter(pos),
        gSideBarOffsetY + 593); // цена литра

    // Ёмкость бака: выравнивание пробелами по разрядам (сравнение с 10 -
    // целочисленное, дальше - по double)
    char text[32];
    DrawMenuText(pGraphicsData, gSideBarOffsetX + 39, gSideBarOffsetY + 675, gMatrix1Font, "0", 0, 0);
    const int capacity = (long)mTankCapacity;
    if (capacity < 10) {
        std::sprintf(text, "   %d", capacity);
    } else if (mTankCapacity < 100.0) {
        std::sprintf(text, "  %d", capacity);
    } else if (mTankCapacity < 1000.0) {
        std::sprintf(text, " %d", capacity);
    } else {
        std::sprintf(text, "%d", capacity);
    }
    DrawMenuText(pGraphicsData, gSideBarOffsetX + 135, gSideBarOffsetY + 675, gMatrix1Font, text, 0, 0);

    // Остаток до целевого уровня и его стоимость.
    const double remaining = (double)mFillPercent * mTankCapacity * 0.01 - mFuelCurrent;
    if (remaining > 0.0) {
        std::sprintf(text, "%3.2f", remaining);
        DrawMenuText(pGraphicsData, gSideBarOffsetX + 75, gSideBarOffsetY + 724, gMatrix1Font, text, 0, 0);
        std::sprintf(text, "%3.2f", GetFuelPricePerLiter(pos) * remaining);
        DrawMenuText(pGraphicsData, gSideBarOffsetX + 155, gSideBarOffsetY + 724, gMatrix1Font, text, 0, 0);
    }

    // Анимация налива: льём 10 единиц в секунду по времени кадра, пока не выбран заказанный
    // объём.
    if (mRefuelAmount > 0.0) {
        const double delta = gTheGame->GetDrawRate() * 10.0;
        mRefuelAmount -= delta;
        mFuelPumped += delta;

        if (mRefuelAmount <= 0.0) {
            mFuelPumped += mRefuelAmount; // снять перелив последнего кадра

            CarVBase* car = gViewerInstance->mAttachedVehicle->mCarData;
            car->mFuelCurve.SetCurveFraction((float)(mFuelPumped + mFuelCurrent));

            PlayerId player    = GetCurrentPlayerId();
            const double money = GetPlayerMoney(player);
            const double cost  = GetFuelPricePerLiter(pos) * mFuelPumped;
            player             = GetCurrentPlayerId();
            SetPlayerMoney(player, money - cost);

            SetActive();
            gTheGame->Preload();
            gViewerInstance->mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
            joySendFFBCommand(8);
        }
    }
    return 0;
}

// 0x520C70
void MenuInGameGas::SpriteClicked(int spriteId) {
    switch (spriteId) {
        case kBtnCancel: // вернуться в игру
            SetActive();
            gTheGame->Preload();
            joySendFFBCommand(8);
            gViewerInstance->mAttachedVehicle->mCarData->mCabState.mSeatMode = 2;
            break;

        case kBtnPay: // начать налив (если предыдущий уже завершён)
            if (!(mRefuelAmount > 0.0)) {
                mRefuelAmount = static_cast<double>(mFillPercent) * mTankCapacity * 0.01 - mFuelCurrent;
                if (mRefuelAmount < 0.0) {
                    mRefuelAmount = 0.0;
                }
                PlayerId playerId = GetCurrentPlayerId();
                double money      = GetPlayerMoney(playerId);
                if (mRefuelAmount + mRefuelAmount > money) {
                    mRefuelAmount = money * 0.5 - 1.0; // хватает только на половину бюджета
                }
                if (mRefuelAmount < 0.0) {
                    mRefuelAmount = 0.0;
                }
                if (mRefuelAmount > 0.0) {
                    Sound* snd = NamedResourceStorage::GetByName<Sound>("refuelSound");
                    snd->Play(1.0f, 1.0f);
                }
            }
            break;

        case kBtnFullTankOn:
            mFillPercent = 100;
            break;

        default:
            break;
    }
}
