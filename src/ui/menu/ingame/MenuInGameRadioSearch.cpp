#include "ui/menu/ingame/MenuInGameRadioSearch.h"

#include "core/SelfListItem.h"
#include "game/ai/Player.h" // gPlayersPool
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/tasks/TaskPager.h"
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "math/Vector3.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameRadio.h"
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"

#include <new>

// Right/bottom считаются от старых left/top, затем left/top перезаписываются
// (иначе bottom берёт уже затёртый top).
static void PlaceSprite(Sprite* s, int32 left, int32 top) {
    s->mRect.right += left - s->mRect.left;
    s->mRect.bottom = top - s->mRect.top + s->mRect.bottom;
    s->mRect.left   = left;
    s->mRect.top    = top;
}

// 0x525A60. 5 слотов лучших игроков = gPlayersPool.end(); обёртка "MENU"(0)
// вокруг контейнера "MENU"(8) с подложкой-маской BackF5cbradio + кнопки F5search/
// F5talk; корень центрируется по экрану от размера маски.
MenuInGameRadioSearch::MenuInGameRadioSearch(ScreenElement* screen)
    : Menu(screen, MakeInGameMenuRect(screen), 0, gMatrix1Font, nullptr) {
    for (int i = 0; i < 5; ++i) {
        mBestPlayer[i] = gPlayersPool.end();
    }
    SetCursors(GetCursorMask());

    // Внешняя обёртка "MENU"(0) и внутренний контейнер "MENU"(8) с подложкой-маской
    SpriteContainer* outer = new SpriteContainer("MENU", 0);
    SpriteContainer* inner = new SpriteContainer("MENU", Sprite::kDrawMask);

    gDefaultStateDataTmp.mMask = NamedResourceStorage::GetByName<Mask>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\BackF5cbradio.msk" : "m_16\\BackF5cbradio.msk");
    inner->mSpriteData[StateDefault] = gDefaultStateDataTmp;
    inner->mSpriteData[StateHover]   = gDefaultStateDataTmp;
    inner->mSpriteData[StateActive]  = gDefaultStateDataTmp;
    inner->mSpriteData[StatePressed] = gDefaultStateDataTmp;

    Sprite* searchBtn = CreateInGameMenuBtn("F5search", kBtnSearch);
    inner->AddChild(searchBtn);
    PlaceSprite(searchBtn, 30, 135);
    Sprite* talkBtn = CreateInGameMenuBtn("F5talk", kBtnTalk);
    inner->AddChild(talkBtn);
    PlaceSprite(talkBtn, 137, 146);

    outer->AddChild(inner);
    outer->RecalcBoundsFromContent();

    // Центр видимой части под полосой; поверхность меню и так начинается под ней
    Mask* backMask       = gDefaultStateDataTmp.mMask;
    const HudSpace space = GetSideHudSpace();
    int32 left           = (space.mWidth - backMask->mWidth) / 2;
    int32 top            = (space.mHeight - kTopBarHeight - backMask->mHeight) / 2;
    PlaceSprite(outer, left, top);

    mParent->AddChild(outer);
}

// 0x525F90. Заморозить фон и отпустить управление, затем пройти глобальный список
// машин: у каждой чужой машины с водителем в радиусе 100 м - категория по снимку
// водителя (тип 5 полиция, 6 мафия, флаг 0x80 оппонент, 0x40 сосед, иначе прочий)
// и ближайший в категории. Выбранной становится категория последнего принятого
// кандидата.
void MenuInGameRadioSearch::Preload() {
    DoScreenshot(&gPauseScreenshot);
    ResetInGameKeyStates();
    SaveMousePosForPause();
    joySendFFBCommand(4);
    ScreenElement::Preload();

    mFoundMask        = 0;
    mCandidateCount   = 0;
    mSelectedCategory = 0;
    for (int i = 0; i < 5; ++i) {
        mBestPlayer[i] = gPlayersPool.end();
        mBestDist[i]   = 100.0;
    }

    Vehicle* const own   = gViewerInstance->mAttachedVehicle;
    const Vector3 ownPos = own->GetTaskPosMatrix().pos;

    for (ListItem* link = *VehicleToLink(own)->mHeadPtr; link; link = link->mNext) {
        Vehicle* const veh = VehicleFromLink(link);
        if (veh == gViewerInstance->mAttachedVehicle || veh->mPlayerId == gPlayersPool.end()) {
            continue;
        }

        const Vector3 pos = veh->GetTaskPosMatrix().pos;
        Vector3 delta;
        delta.x           = pos.x - ownPos.x;
        delta.y           = pos.y - ownPos.y;
        delta.z           = pos.z - ownPos.z;
        const double dist = delta.Length();
        // NaN проходит все сравнения дистанции
        if (dist > 100.0) {
            continue;
        }

        const PlayerId player = veh->mPlayerId;
        PlayerData data;
        GetPlayerData(player, &data);

        int category;
        if (data.mRole == kRolePolice) {
            category = kCategoryPolice;
        } else if (data.mRole == kRoleMafia) {
            category = kCategoryMafia;
        } else if ((GetPlayerFlags(player) & AI_Player::kFlagCompetitor) != 0) {
            category = kCategoryCompetitor;
        } else if ((GetPlayerFlags(player) & AI_Player::kFlagForSale) != 0) {
            category = kCategoryForSale;
        } else {
            category = kCategoryOther;
        }
        if (dist > mBestDist[category]) {
            continue;
        }
        mBestDist[category] = dist;
        mFoundMask |= 1u << category;
        mBestPlayer[category] = player;
        mSelectedCategory     = category;
        ++mCandidateCount;
    }
}

// 0x526380. F5 или ESC -> выход из меню обратно в игру: скриншот -> флаги ->
// пейджер -> SetActive -> Preload -> мышь -> FFB; всегда возврат базового.
int MenuInGameRadioSearch::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);
    if (data->id == platform::kEvKeyDown && (data->keyPressed == platform::kKeyF5 || data->keyPressed == platform::kKeyEscape)) {
        if (gPauseScreenshot) {
            delete gPauseScreenshot;
        }
        gPauseScreenshot = nullptr;
        gTheGame->bFlags |= ScreenElement::kScreenShown;
        ResetPagerFlag();
        SetActive();
        gTheGame->Preload();
        PutMouseAt320x240();
        joySendFFBCommand(8);
    }
    return ScreenSprite::ProcessEvents(data);
}

// 0x525E80. Фон-скриншот паузы, дерево меню и строка
// состояния: "никого нет" либо строка выбранной категории; категория вне
// kCategory* (сравнение беззнаковое) - без строки. Шрифт - "matrix.fon" пейджера.
int MenuInGameRadioSearch::RenderMenu(GfxSurface* data) {
    InGameMenuRenderBackdrop(this, data);

    const int left = mChildren->mRect.left;
    const int top  = mChildren->mRect.top;
    int localeId;
    if (mCandidateCount == 0) {
        localeId = kStrNobody;
    } else if (mSelectedCategory <= kCategoryOther) {
        localeId = kStrRadioPolice + static_cast<int>(mSelectedCategory);
    } else {
        return 0;
    }
    const char* text = GetLocaleString(localeId);
    DrawMenuText(pGraphicsData, left + 0x33, top + 0x74, gTaskPager->mMatrixFont, text, 4, 0);
    return 0;
}

// 0x525D50. F5search перебирает категории с найденным игроком, F5talk
// открывает диалог выбранной категории и возвращает активность этому меню.
void MenuInGameRadioSearch::SpriteClicked(int spriteId) {
    if (spriteId == kBtnSearch) {
        if (mCandidateCount == 0) {
            return;
        }
        do {
            mSelectedCategory = (mSelectedCategory + 1) % 5;
        } while (mBestPlayer[mSelectedCategory] == gPlayersPool.end() || (mFoundMask & (1u << mSelectedCategory)) == 0);
        return;
    }
    if (spriteId != kBtnTalk || mCandidateCount == 0) {
        return;
    }
    MenuInGameRadio* dialog;
    switch (mSelectedCategory) {
        case kCategoryPolice:
            dialog = gMenuInGameRadioPolice;
            break;
        case kCategoryMafia:
            dialog = gMenuInGameRadioMafia;
            break;
        case kCategoryCompetitor:
            dialog = gMenuInGameRadioOpponent;
            break;
        case kCategoryForSale:
        case kCategoryOther:
            dialog = gMenuInGameRadioNeighbor;
            break;
        default:
            return;
    }
    dialog->OpenWithPlayer(mBestPlayer[mSelectedCategory]);
    SetActive();
}
