#include "ui/menu/ingame/MenuInGameRadio.h"

#include "audio/Sound.h"
#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "game/ai/Player.h"
#include "game/core/ScreenElement.h"
#include "game/core/TheGame.h"
#include "game/economy/VehicleOffer.h" // VehicleOfferInfo + queryVehicleOffer
#include "game/tasks/viewer/Viewer.h"
#include "game/vehicle/Vehicle.h"
#include "game/vehicle/VehicleGlobals.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "graphics/Mask.h"
#include "graphics/SurfaceStore.h"
#include "graphics/Texture.h"
#include "io/Joystick.h"
#include "platform/Events.h"
#include "ui/ControllerData.h"
#include "ui/Font.h"
#include "ui/Locale.h"
#include "ui/hud/HudLayout.h"
#include "ui/menu/ingame/InGameMenu.h"
#include "ui/menu/ingame/MenuInGameMy.h" // gMenuInGameMy - фото/бейджи
#include "ui/sprite/Sprite.h"
#include "ui/sprite/SpriteContainer.h"

#include <cstdio>
#include <cstring>
#include <new>
#include <vector>

// Имена грузовиков для масок выбора (m1x\<name><1..4>.msk); читаются только в mode 1/3.
static const char* const kTruckNames[27]       = {"Daf", "Freightliner", "International", "Kamaz", "Kenworth", "Mack", "Mercedes", "Peterbilt", "Renault", "Scania", "Storm", "Volvo", "Zil", "DafR", "Sobol", "KamazR", "MercedesR", "RenaultR", "ScaniaR", "StormR", "VolvoR", "ZilR", "BmwM5", "Patrol", "Gazelle", "Toyota", "Cayman"}; // 0x675B38
static const char* const* const kTruckNamesEnd = kTruckNames + 27;

// Код действия по кнопке-вопросу (индекс id-190): битовая маска для
// queryBribeSum/offerBribe. -1 = "вопрос без действия" (сразу выход в игру).
// 1/2/4 полиция, 8/4/4 мафия, 0x20/0x10 оппонент, 0x40 сосед (платная техпомощь).
static const int kRadioActionCodes[16] = {1, 2, 4, -1, 8, 4, 4, -1, 32, 16, -1, -1, 64, 64, -1, -1}; // 0x675C50

// Имена моделей (не масок) для запроса дилеру: 27 базовых имён, из которых
// MakeTruckModelName использует 0..22 и дописывает номер расцветки 1..4, и
// плоская таблица 4x4 готовых имён для машин 23..26.
static const char* const kTruckModelNames[27]        = {"DAF_TRACTOR", "FREIGHTLINER_TRACTOR", "INTERNATIONAL_TRACTOR", "KAMAZ_TRACTOR", "KENWORTH_TRACTOR", "MACK_TRACTOR", "MERCEDES_TRACTOR", "PETERBILT_TRACTOR", "RENAULT_TRACTOR", "SCANIA_TRACTOR", "URAGAN_TRACTOR", "VOLVO_TRACTOR", "ZIL_TRACTOR", "DAF_LORRY", "GAZEL_LORRY", "KAMAZ_LORRY", "MERCEDES_LORRY", "RENAULT_LORRY", "SCANIA_LORRY", "STORM_LORRY", "VOLVO_LORRY", "ZIL_LORRY", "BMW_M5_", "BMW_M5_", "BMW_M5_", "BMW_M5_", "BMW_M5_"}; // 0x675BA4
static const char* const kTruckModelNamesByColor[16] = {"JEEP_NISSAN_GREEN", "JEEP_NISSAN_BLACK", "JEEP_NISSAN_WHITE", "JEEP_NISSAN_VIOLET", "GAZEL_BLUE_VAN", "GAZEL_GREEN_VAN", "GAZEL_GRAY_VAN", "GAZEL_RED_VAN", "JEEP_TOYOTA_GREEN", "JEEP_TOYOTA_BLACK", "JEEP_TOYOTA_PINK", "JEEP_TOYOTA_BROWN", "CAYMAN1", "CAYMAN2", "CAYMAN3", "CAYMAN4"};                                                                                                                                                          // 0x675C10
// 0x6CE8D4 - общий буфер имени модели
static char kTruckModelNameBuf[132] = {};

// 0x5231A0 - собрать имя модели по индексам грузовика и расцветки. Возврат - общий буфер.
static char* MakeTruckModelName(int truckIndex, int colorIndex) {
    if (truckIndex >= 23) {
        sprintf(kTruckModelNameBuf, "%s", kTruckModelNamesByColor[4 * truckIndex + colorIndex - 92]);
    } else {
        sprintf(kTruckModelNameBuf, "%s%d", kTruckModelNames[truckIndex], colorIndex + 1);
    }
    return kTruckModelNameBuf;
}

// Хендл игрока копируется плоско, без refcount.
// Каталог ресурсов внутриигрового меню (m_15/m_16 по глубине) - с подчёркиванием.
static const char* DepthDir() {
    return GetDepthModeForRes() == kResDepth15 ? "m_15" : "m_16";
}

static Mask* LoadMask(const char* base) {
    char name[64];
    sprintf(name, "%s\\%s", DepthDir(), base);
    return NamedResourceStorage::GetByName<Mask>(name);
}
static Texture* LoadTex(const char* base) {
    char name[64];
    sprintf(name, "%s\\%s", DepthDir(), base);
    return NamedResourceStorage::GetByName<Texture>(name);
}

// Заливка 4 состояний контейнера маской-подложкой; маска остаётся и в общем
// gDefaultStateDataTmp4 - по последней центруется корень (у mode 1/3 это маска
// грузовика).
static void SetBackdrop(SpriteContainer* c, const char* maskBase) {
    Sprite::gDefaultStateDataTmp4.mMask  = LoadMask(maskBase);
    c->mSpriteData[Sprite::StateDefault] = Sprite::gDefaultStateDataTmp4;
    c->mSpriteData[Sprite::StateHover]   = Sprite::gDefaultStateDataTmp4;
    c->mSpriteData[Sprite::StateActive]  = Sprite::gDefaultStateDataTmp4;
    c->mSpriteData[Sprite::StatePressed] = Sprite::gDefaultStateDataTmp4;
}

// Right/bottom считаются от старых left/top, затем left/top перезаписываются
// (иначе bottom берёт уже затёртый top).
static void PlaceSprite(Sprite* s, int32 left, int32 top) {
    s->mRect.right += left - s->mRect.left;
    s->mRect.bottom = top - s->mRect.top + s->mRect.bottom;
    s->mRect.left   = left;
    s->mRect.top    = top;
}

static Sprite* AddButton(SpriteContainer* c, const char* tex, int id, int32 left, int32 top) {
    Sprite* b = CreateInGameMenuBtn(tex, id);
    c->AddChild(b);
    PlaceSprite(b, left, top);
    return b;
}

// Под-экран выбора грузовика (mode 1/3): подложка BackF5tru + 5 кнопок.
static SpriteContainer* BuildTruckContainer(SpriteContainer* root) {
    SpriteContainer* truck = new SpriteContainer("MENU", Sprite::kDrawMask);
    SetBackdrop(truck, "BackF5tru.msk");
    AddButton(truck, "F5tr_ok", MenuInGameRadio::kBtnDealOk, 59, 356);
    AddButton(truck, "F5tr_canc", MenuInGameRadio::kBtnDealCancel, 141, 356);
    AddButton(truck, "F5tr_l", MenuInGameRadio::kBtnTruckPrev, 35, 84);
    AddButton(truck, "F5tr_r", MenuInGameRadio::kBtnTruckNext, 225, 84);
    AddButton(truck, "F5tr_col", MenuInGameRadio::kBtnTruckColor, 106, 186);
    root->AddChild(truck);
    return truck;
}

// 0x523200. Строит меню связи по режиму: подложка + текстуры ответов + контейнеры
// кнопок-вопросов/ok-canc (+ выбор грузовика для mafia/сосед), таблица масок
// грузовиков, бейджи/фото игроков; корень центрируется по экрану.
MenuInGameRadio::MenuInGameRadio(ScreenElement* screen, int mode)
    : Menu(screen, ScreenElement::DefaultPos, 0, gMatrix1Font, nullptr) {
    mPartner = gPlayersPool.end();
    mMode    = mode;
    SetCursors(GetCursorMask());

    // Корневой контейнер-подложка "MENU"(8)
    SpriteContainer* root = new SpriteContainer("MENU", Sprite::kDrawMask);

    switch (mode) {
        case kModePolice: // полиция: 4 вопроса, ответы whats/cost
            SetBackdrop(root, "BackF5pol.msk");
            mTexAnswer1    = LoadTex("F5p_ans_whats.txr");
            mTexAnswerCost = LoadTex("F5p_ans_cost.txr");
            mAskContainer  = new SpriteContainer("MENU", 0);
            AddButton(mAskContainer, "F5p_ask1", kBtnPoliceAsk1, 11, 205);
            AddButton(mAskContainer, "F5p_ask2", kBtnPoliceAsk2, 11, 250);
            AddButton(mAskContainer, "F5p_ask3", kBtnPoliceAsk3, 11, 295);
            AddButton(mAskContainer, "F5p_ask4", kBtnPoliceAsk4, 11, 340);
            root->AddChild(mAskContainer);
            mOkCancelContainer = new SpriteContainer("MENU", 0);
            AddButton(mOkCancelContainer, "F5p_ok", kBtnDealOk, 11, 250);
            AddButton(mOkCancelContainer, "F5p_canc", kBtnDealCancel, 11, 295);
            root->AddChild(mOkCancelContainer);
            break;

        case kModeMafia: // мафия: 4 вопроса, ответы hell/cost + выбор грузовика
            SetBackdrop(root, "BackF5maf.msk");
            mTexAnswer1    = LoadTex("F5m_ans_hell.txr");
            mTexAnswerCost = LoadTex("F5m_ans_cost.txr");
            mAskContainer  = new SpriteContainer("MENU", 0);
            AddButton(mAskContainer, "F5m_ask1", kBtnMafiaAsk1, 11, 205);
            AddButton(mAskContainer, "F5m_ask2", kBtnMafiaAsk2, 11, 250);
            AddButton(mAskContainer, "F5m_ask3", kBtnMafiaNeedTruck, 11, 295);
            AddButton(mAskContainer, "F5m_ask4", kBtnMafiaAsk4, 11, 340);
            root->AddChild(mAskContainer);
            mOkCancelContainer = new SpriteContainer("MENU", 0);
            AddButton(mOkCancelContainer, "F5m_ok", kBtnDealOk, 11, 250);
            AddButton(mOkCancelContainer, "F5m_canc", kBtnDealCancel, 11, 295);
            root->AddChild(mOkCancelContainer);
            mTruckContainer = BuildTruckContainer(root);
            break;

        case kModeOpponent: // оппонент: 3 вопроса, ответы probl/cost/noway
            SetBackdrop(root, "BackF5opp.msk");
            mTexAnswer1    = LoadTex("F5o_ans_probl.txr");
            mTexAnswerCost = LoadTex("F5o_ans_cost.txr");
            mTexAnswer3    = LoadTex("F5o_ans_noway.txr");
            mAskContainer  = new SpriteContainer("MENU", 0);
            AddButton(mAskContainer, "F5o_ask1", kBtnOpponentAsk1, 11, 205);
            AddButton(mAskContainer, "F5o_ask2", kBtnOpponentAsk2, 11, 250);
            AddButton(mAskContainer, "F5o_ask3", kBtnOpponentAsk3, 11, 295);
            root->AddChild(mAskContainer);
            mOkCancelContainer = new SpriteContainer("MENU", 0);
            AddButton(mOkCancelContainer, "F5o_ok", kBtnDealOk, 11, 250);
            AddButton(mOkCancelContainer, "F5o_canc", kBtnDealCancel, 11, 295);
            root->AddChild(mOkCancelContainer);
            break;

        case kModeNeighbour: // сосед: 3 вопроса, ответы need/cost/nochan + выбор грузовика
            SetBackdrop(root, "BackF5nei.msk");
            mTexAnswer1    = LoadTex("F5n_ans_need.txr");
            mTexAnswerCost = LoadTex("F5n_ans_cost.txr");
            mTexAnswer3    = LoadTex("F5n_ans_nochan.txr");
            mAskContainer  = new SpriteContainer("MENU", 0);
            AddButton(mAskContainer, "F5n_ask1", kBtnNeighbourRoadHelp, 11, 205);
            AddButton(mAskContainer, "F5n_ask2", kBtnNeighbourNeedTruck, 11, 250);
            AddButton(mAskContainer, "F5n_ask3", kBtnNeighbourAsk3, 11, 295);
            root->AddChild(mAskContainer);
            mOkCancelContainer = new SpriteContainer("MENU", 0);
            AddButton(mOkCancelContainer, "F5n_ok", kBtnDealOk, 11, 250);
            AddButton(mOkCancelContainer, "F5n_canc", kBtnDealCancel, 11, 295);
            root->AddChild(mOkCancelContainer);
            mTruckContainer = BuildTruckContainer(root);
            break;

        default:
            break;
    }

    // Таблица масок грузовиков 27x4 (только мафия/сосед): m1x\<name><1..4>.msk
    if (mMode == kModeMafia || mMode == kModeNeighbour) {
        Mask** dst = mTruckMasks;
        char name[64];
        for (const char* const* names = kTruckNames; names < kTruckNamesEnd; ++names) {
            for (int color = 1; color <= 4; ++color) {
                sprintf(name, "%s\\%s%d.msk", GetDepthModeForRes() == kResDepth15 ? "m15" : "m16", *names, color);
                *dst++ = NamedResourceStorage::GetByName<Mask>(name);
            }
        }
    }

    // Спрятать под-контейнеры (mIsDisabled = 1); показываются по ходу автомата
    if (mTruckContainer) {
        mTruckContainer->mIsDisabled = 1;
    }
    mOkCancelContainer->mIsDisabled = 1;
    mAskContainer->mIsDisabled      = 1;

    root->RecalcBoundsFromContent();

    // Центр видимой части под полосой, размер - по последней загруженной маске (у mode 1/3 -
    // грузовик); поверхность меню - весь кадр
    Mask* backMask       = gDefaultStateDataTmp4.mMask;
    int mw               = static_cast<uint16>(backMask->mWidth);
    int mh               = static_cast<uint16>(backMask->mHeight);
    const HudSpace space = GetSideHudSpace();
    int32 cx             = (space.mWidth - mw) / 2;
    int32 cy             = (space.mHeight + kTopBarHeight - mh) / 2;
    PlaceSprite(root, cx, cy);
    mParent->AddChild(root);

    // Фото игроков и бейджи категорий
    mTexPlayer[0] = LoadTex("F5p_player.txr");
    mTexPlayer[1] = LoadTex("F5m_player.txr");
    mTexPlayer[2] = LoadTex("F5o_player.txr");
    mTexPlayer[3] = LoadTex("F5n_player.txr");
    mTexBadge[0]  = LoadTex("F5p_pol.txr");
    mTexBadge[1]  = LoadTex("F5m_maf.txr");
    mTexBadge[2]  = LoadTex("F5o_opp.txr");
    mTexBadge[3]  = LoadTex("F5n_nei.txr");
}

// Хвост всех выходов "меню отпускает управление -> игра".
void MenuInGameRadio::LeaveToGame() {
    CloseFrozenPause();
    SetActive();
    gTheGame->Preload();
    PutMouseAt320x240();
    joySendFFBCommand(8);
}

// 0x526380. F5 или ESC -> выход из меню в игру; всегда возврат базового.
int MenuInGameRadio::ProcessEvents(void* controllerData) {
    ControllerData* data = static_cast<ControllerData*>(controllerData);
    if (data->id == platform::kEvKeyDown && (data->keyPressed == platform::kKeyF5 || data->keyPressed == platform::kKeyEscape)) {
        LeaveToGame();
    }
    return ScreenSprite::ProcessEvents(data);
}

// 0x5251E0. Экран-автомат поверх собственного контейнера:
// реплика-ответ / сумма / экран выбора грузовика, плюс левый бейдж собеседника или
// фото игрока и уборка звуковых голосов кадра. Всё позиционируется от
// левого-верхнего угла корневого контейнера меню.
int MenuInGameRadio::RenderMenu(GfxSurface* data) {
    DrawContainer(data);

    Sprite* root      = GetChildren();
    const int32 baseX = root->mRect.left;
    const int32 baseY = root->mRect.top;

    char text[24];
    switch (mState) {
        case kStateGreeting: { // приветствие: реплика-текстура, через 3 с обратно к вопросам
            DrawTexture2(pGraphicsData, baseX + 132, baseY + 20, mTexAnswer1);
            const double limit = mTimestamp + 3000.0;
            if (GameTimeMs() > limit) {
                mState                     = kStateQuestions;
                mAskContainer->mIsDisabled = 0;
            }
            break;
        }

        case kStateDeal: // сумма сделки / счёт техпомощи
            DrawTexture2(pGraphicsData, baseX + 132, baseY + 20, mTexAnswerCost);
            sprintf(text, "%d", static_cast<int>(mBribeSum));
            DrawMenuText(pGraphicsData, baseX + 170, baseY + 75, gMatrix1Font, text, 4, 0);
            break;

        case kStateRefusal: { // отказ, через 3 с обратно к вопросам
            DrawTexture2(pGraphicsData, baseX + 132, baseY + 20, mTexAnswer3);
            const double limit = mTimestamp + 3000.0;
            if (GameTimeMs() > limit) {
                mState                     = kStateQuestions;
                mAskContainer->mIsDisabled = 0;
            }
            break;
        }

        case kStateTruckChoice: { // экран выбора грузовика (мафия/сосед)
            VehicleOfferInfo info;

            // Крутим модели, пока дилер не предложит очередную (1 = "такой у него
            // нет"); направление - последняя нажатая стрелка.
            for (;;) {
                const char* model = MakeTruckModelName(mTruckIndex, mColorIndex);
                if (queryVehicleOffer(gViewerInstance->mAttachedVehicle->mPlayerId,
                        mPartner,
                        model,
                        &info) != 1) {
                    break;
                }
                if (mTruckScrollDir) {
                    mTruckIndex = (mTruckIndex + 1) % 27;
                } else if (--mTruckIndex < 0) {
                    mTruckIndex += 27;
                }
            }

            DrawMask2(pGraphicsData, baseX + 60, baseY + 18, mTruckMasks[4 * mTruckIndex + mColorIndex], -1);

            snprintf(text, sizeof(text), "%s", info.mDisplayName);
            DrawMenuText(pGraphicsData, baseX + 103, baseY + 235, gMatrix1Font, text, 4, 0);

            const int32 col = baseX + 143;
            sprintf(text, "%d", static_cast<int>(info.mEnginePower));
            DrawMenuText(pGraphicsData, col, baseY + 255, gMatrix1Font, text, 4, 0);
            sprintf(text, "%d", static_cast<int>(info.mLoadCapacity));
            DrawMenuText(pGraphicsData, col, baseY + 275, gMatrix1Font, text, 4, 0);

            // Мигание строки дилера: период 1000 мс (0.002 * мс, чётность целой части)
            if ((static_cast<int>(GameTimeMs() * 0.002) % 2) != 0) {
                DrawMenuText(pGraphicsData, col, baseY + 295, gMatrix1Font, info.mLocationName, 4, 0);
            }
            sprintf(text, "%d", static_cast<int>(info.mPrice));
            DrawMenuText(pGraphicsData, col, baseY + 335, gMatrix1Font, text, 4, 0);
            return 0; // этот путь не доходит до уборки голосов
        }

        default:
            if (mState > kStatePending) {
                // "Запустить реплику собеседника": ждём тишины, выбираем голос по
                // состоянию/режиму, играем и уходим в 12/13/14. mCurrentVoice и
                // mVoice[] на null не проверяются.
                if (mCurrentVoice->mIsPlaying) {
                    break;
                }
                if (mState == kStateDealPending) {
                    mCurrentVoice = (mMode < kModeOpponent) ? mVoice[1] : mVoice[2];
                } else if (mState == kStateRefusalPending) {
                    mCurrentVoice = mVoice[1];
                } else if (mMode == kModeMafia) {
                    mCurrentVoice = mVoice[2];
                } else {
                    mCurrentVoice = mVoice[4];
                }
                mCurrentVoice->Play(1.0f, 1.0f);
                mState -= kStateStep;
            } else if (mState > kStatePlaying) {
                if (mCurrentVoice->mIsPlaying) {
                    // Реплика ещё звучит - рисуем сам ответ
                    if (mState == kStateDealPlaying) {
                        DrawTexture2(pGraphicsData, baseX + 132, baseY + 20, mTexAnswerCost);
                        char dest[24];
                        sprintf(dest, "%d", static_cast<int>(mBribeSum));
                        DrawMenuText(pGraphicsData, baseX + 170, baseY + 75, gMatrix1Font, dest, 4, 0);
                    } else if (mState == kStateRefusalPlaying) {
                        DrawTexture2(pGraphicsData, baseX + 132, baseY + 20, mTexAnswer3);
                    }
                } else {
                    // Отзвучала - показать нужный контейнер и уйти в 2/3/4
                    if (mState == kStateDealPlaying) {
                        mOkCancelContainer->mIsDisabled = 0;
                    } else if (mState == kStateTruckChoicePlaying) {
                        mTruckContainer->mIsDisabled = 0;
                    }
                    mState -= kStateStep;
                }
            }
            break;
    }

    // Левый верхний угол: бейдж категории собеседника (пока реплика не показана)
    // либо портрет собеседника рядом с фото игрока.
    // Проверки mState == kStateTruckChoice у оппонента и соседа не срабатывают:
    // это состояние возвращается из switch выше.
    if (mMode == kModePolice) {
        if (mState == kStateGreeting || mState == kStateDealPlaying) {
            DrawTexture2(pGraphicsData, baseX + 19, baseY + 20, mTexBadge[0]);
            DrawTexture2(pGraphicsData, baseX + 25, baseY + 26, gMenuInGameMy->GetEscPoliceByPhotoId(GetPlayerPhotoId(mPartner)));
        } else {
            DrawTexture2(pGraphicsData, baseX + 149, baseY + 90, mTexPlayer[0]);
            PlayerId me = GetCurrentPlayerId();
            DrawTexture2(pGraphicsData, baseX + 155, baseY + 96, gMenuInGameMy->GetEscPhotoByPhotoId(GetPlayerPhotoId(me)));
        }
    } else if (mMode == kModeMafia) {
        if (mState == kStateGreeting || mState == kStateDealPlaying) {
            DrawTexture2(pGraphicsData, baseX + 19, baseY + 20, mTexBadge[1]);
            DrawTexture2(pGraphicsData, baseX + 25, baseY + 26, gMenuInGameMy->GetEscMafiaByPhotoId(GetPlayerPhotoId(mPartner)));
        } else {
            DrawTexture2(pGraphicsData, baseX + 149, baseY + 90, mTexPlayer[1]);
            PlayerId me = GetCurrentPlayerId();
            DrawTexture2(pGraphicsData, baseX + 155, baseY + 96, gMenuInGameMy->GetEscPhotoByPhotoId(GetPlayerPhotoId(me)));
        }
    } else {
        const int slot = (mMode == kModeOpponent) ? kModeOpponent : kModeNeighbour;
        if (mState == kStateGreeting || mState == kStateDealPlaying || mState == kStateTruckChoicePlaying || mState == kStateRefusalPlaying) {
            DrawTexture2(pGraphicsData, baseX + 19, baseY + 20, mTexBadge[slot]);
            DrawTexture2(pGraphicsData, baseX + 25, baseY + 26, gMenuInGameMy->GetEscPhoto52());
        } else if (mState != kStateTruckChoice) {
            DrawTexture2(pGraphicsData, baseX + 149, baseY + 90, mTexPlayer[slot]);
            PlayerId me = GetCurrentPlayerId();
            DrawTexture2(pGraphicsData, baseX + 155, baseY + 96, gMenuInGameMy->GetEscPhotoByPhotoId(GetPlayerPhotoId(me)));
        }
    }

    gGameApp.ReapStaleVoices();
    return 0;
}

// 0x5244C0. Два экрана по mState:
//  - kStateQuestions: список вопросов. Играется реплика игрока, кнопка гасится,
//    из таблицы берётся код действия. -1 -> просто выход в игру; "нужна машина" ->
//    экран выбора грузовика; иначе если ответ по этому вопросу уже получен
//    (mAnswerAvail) - у полиции сделка проводится сразу с закрытием меню, у мафии
//    это невозможная ситуация (лог), у остальных пауза-реплика; если ответа ещё
//    нет - считается сумма (kBtnNeighbourRoadHelp = техпомощь, база 500).
//  - kStateDeal/kStateTruckChoice: стрелки крутят модель и расцветку, kBtnDealOk -
//    заказ машины / оплата техпомощи / сделка, kBtnDealCancel - отмена.
void MenuInGameRadio::SpriteClicked(int spriteId) {
    if (mState == kStateQuestions) {
        if (spriteId < kBtnAskFirst || spriteId > kBtnAskLast) {
            return;
        }
        const int slot = (spriteId - kBtnAskFirst) % 4;
        mCurrentVoice  = mVoiceBank[slot];
        if (mCurrentVoice) {
            mCurrentVoice->Play(1.0f, 1.0f);
        }
        mCurrentButton              = mAskContainer->GetChildById(spriteId);
        mCurrentButton->mIsDisabled = 1;

        mActionCode = kRadioActionCodes[spriteId - kBtnAskFirst];
        if (mActionCode == -1) { // вопрос без действия - разговор окончен
            LeaveToGame();
            return;
        }
        if (spriteId == kBtnMafiaNeedTruck || spriteId == kBtnNeighbourNeedTruck) { // "нужна машина" - к выбору грузовика
            mState                     = kStateTruckChoicePending;
            mAskContainer->mIsDisabled = 1;
            return;
        }
        if (mAnswerAvail[slot]) {
            if (mMode == kModePolice) {
                // Полиция: сделка проходит сразу и меню закрывается
                offerBribe(gViewerInstance->mAttachedVehicle->mPlayerId, mPartner, mActionCode);
                LeaveToGame();
            } else if (mMode == kModeMafia) {
                LogError("for Mafia this incorrect situation", nullptr);
            } else {
                mState     = kStateRefusalPending;
                mTimestamp = GameTimeMs();
            }
            mAskContainer->mIsDisabled = 1;
            return;
        }
        // Ответа ещё нет - показываем сумму
        mState     = kStateDealPending;
        double sum = 0.0;
        if (spriteId == kBtnNeighbourRoadHelp) { // "нужна помощь на дороге" - счёт техпомощи, база 500
            mBribeSum = CalcRoadAssistCost(500.0);
        } else {
            PlayerId me = GetCurrentPlayerId();
            queryBribeSum(me, mPartner, mActionCode, &sum);
            mBribeSum = sum;
        }
        mAskContainer->mIsDisabled = 1;
        return;
    }

    if (mState != kStateDeal && mState != kStateTruckChoice) {
        return;
    }

    switch (spriteId) {
        case kBtnTruckNext: // следующий грузовик
            mTruckScrollDir = 1;
            mTruckIndex     = (mTruckIndex + 1) % 27;
            break;

        case kBtnTruckPrev: // предыдущий грузовик
            mTruckScrollDir = 0;
            if (--mTruckIndex < 0) {
                mTruckIndex += 27;
            }
            break;

        case kBtnTruckColor: // следующая расцветка
            mColorIndex = (mColorIndex + 1) % 4;
            break;

        case kBtnDealOk:
            if (mState == kStateDeal && mVoiceBank[4]) {
                mVoiceBank[4]->Play(1.0f, 1.0f);
            }
            if (mState == kStateTruckChoice && mVoiceBank[6]) {
                mVoiceBank[6]->Play(1.0f, 1.0f);
            }
            if (mTruckContainer && mTruckContainer->mIsDisabled != 1) {
                // Открыт экран выбора грузовика - заказываем выбранную модель
                const char* model = MakeTruckModelName(mTruckIndex, mColorIndex);
                orderVehicle(gViewerInstance->mAttachedVehicle->mPlayerId, mPartner, model);
            } else if (mActionCode == static_cast<int>(kBribePaidAssistance)) {
                // Платная техпомощь (сосед): счёт посчитан в mState 1
                PayRoadAssist(mBribeSum, kStrRepairFee);
                // Машину перенесло: под стоящим миром кадр остался бы со старой камерой
                LeaveToGame();
                return;
            } else {
                offerBribe(gViewerInstance->mAttachedVehicle->mPlayerId, mPartner, mActionCode);
                if (mActionCode == static_cast<int>(kBribeRivalDropOrders)) { // разговор окончен
                    LeaveToGame();
                    return;
                }
            }
            if (mTruckContainer) {
                mTruckContainer->mIsDisabled = 1;
            }
            mOkCancelContainer->mIsDisabled = 1;
            mAskContainer->mIsDisabled      = 0;
            mState                          = kStateQuestions;
            break;

        case kBtnDealCancel:
            if (mState == kStateDeal && mVoiceBank[5]) {
                mVoiceBank[5]->Play(1.0f, 1.0f);
            }
            if (mState == kStateTruckChoice && mVoiceBank[7]) {
                mVoiceBank[7]->Play(1.0f, 1.0f);
            }
            if (mTruckContainer) {
                mTruckContainer->mIsDisabled = 1;
            }
            mOkCancelContainer->mIsDisabled = 1;
            mAskContainer->mIsDisabled      = 0;
            mState                          = kStateQuestions;
            if (mMode == kModePolice) { // у полиции отказ = конец разговора
                LeaveToGame();
            }
            break;

        default:
            break;
    }
}

void MenuInGameRadio::OpenWithPlayer(PlayerId player) {
    ScreenElement::Preload();
    mPartner          = player;
    const PlayerId me = gViewerInstance->mAttachedVehicle->mPlayerId;

    PlayerData data;
    GetPlayerData(player, &data);
    char sex[8];
    strcpy(sex, data.mSex == 1 ? "m" : "f");

    // Реплики игрока по режиму: первый номер и через сколько номеров от него
    // лежат ok/canc.
    int32 myVoiceBase = 0;
    int32 okCancelGap = 4;
    char role[24]     = {};
    switch (mMode) {
        case kModePolice:
            myVoiceBase = 1;
            strcpy(role, "police");
            break;
        case kModeMafia:
            myVoiceBase = 7;
            strcpy(role, "mafia");
            break;
        case kModeOpponent:
            myVoiceBase = 13;
            strcpy(role, "oponent");
            okCancelGap = 3;
            break;
        case kModeNeighbour:
            myVoiceBase = 18;
            strcpy(role, "driver");
            okCancelGap = 3;
            break;
        default:
            break;
    }

    char name[64];
    for (int32 i = 0; i < 5; ++i) {
        sprintf(name, "%s%d_%sSound", role, i + 1, sex);
        mVoice[i] = NamedResourceStorage::GetByName<Sound>(name);
    }
    if (mVoice[0]) {
        mVoice[0]->Play(1.0f, 1.0f);
    }

    GetPlayerData(me, &data);
    strcpy(sex, data.mSex == 1 ? "m" : "f");
    const int32 voiceNumbers[8] = {myVoiceBase,
        myVoiceBase + 1,
        myVoiceBase + 2,
        myVoiceBase + 3,
        myVoiceBase + okCancelGap,
        myVoiceBase + okCancelGap + 1,
        23,
        24};
    for (int32 i = 0; i < 8; ++i) {
        sprintf(name, "%02d%sSound", voiceNumbers[i], sex);
        mVoiceBank[i] = NamedResourceStorage::GetByName<Sound>(name);
    }

    mState         = kStateGreeting;
    mCurrentButton = nullptr;
    mTimestamp     = GameTimeMs();
    if (mTruckContainer) {
        mTruckContainer->mIsDisabled = 1;
    }
    mOkCancelContainer->mIsDisabled = 1;
    mAskContainer->mIsDisabled      = 1;
    mAnswerAvail[0] = mAnswerAvail[1] = mAnswerAvail[2] = mAnswerAvail[3] = 0;
    mActionCode                                                           = 0;

    // Вопросы, на которые собеседник заведомо не ответит, гасятся.
    for (int32 i = 0; i < 4; ++i) {
        const int32 index    = mMode * 4 + i;
        const int32 action   = kRadioActionCodes[index];
        Sprite* const button = mAskContainer->GetChildById(index + kBtnAskFirst);
        if (!button) {
            continue;
        }
        int32 disabled  = 0;
        mAnswerAvail[i] = 0;
        if (action != -1) {
            const int32 id = button->GetSpriteId();
            if (id == kBtnMafiaNeedTruck || id == kBtnNeighbourNeedTruck) {
                VehicleOfferInfo info;
                if (queryVehicleOffer(gViewerInstance->mAttachedVehicle->mPlayerId, mPartner, nullptr, &info) == 3) {
                    disabled = 1;
                }
            } else {
                double sum;
                const int32 result = queryBribeSum(me, mPartner, action, &sum);
                if (result == 1) {
                    disabled = 1;
                } else if (result == 2) {
                    mAnswerAvail[i] = 1;
                }
            }
        }
        button->mIsDisabled = disabled;
    }

    // У оппонента и соседа портрет - отражённое фото собеседника.
    if (mMode > kModeMafia) {
        gSurfaces.CopySurface16(gMenuInGameMy->GetEscPhoto52()->mDDSurface,
            gMenuInGameMy->GetEscPhotoByPhotoId(GetPlayerPhotoId(mPartner))->mDDSurface,
            COPY_MIRROR);
    }
}
