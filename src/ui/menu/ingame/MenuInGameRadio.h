#pragma once
#include "ui/menu/Menu.h"
// PlayerId - псевдоним (итератор списка записей игроков), форвард-объявить его нельзя.
#include "game/ai/PlayerId.h"
#include "game/economy/VehicleOffer.h"

class GfxSurface;
class ScreenElement;
class Sprite;
class SpriteContainer;
class Texture;
class Mask;
class Sound;

// 0x64E960 - внутриигровое меню связи по радио (F5): диалог с найденным игроком.
// InitInGameMenus строит его четырежды с режимом 0..3 = полиция/мафия/оппонент/сосед.
// Режимы 1/3 (мафия/сосед) добавляют под-экран выбора грузовика (27 машин x 4 расцветки).
//
// Автомат mState (пишут UpdateMenu и SpriteClicked): kState*Pending - "запустить
// реплику собеседника" (UpdateMenu ждёт тишины, стартует голос и делает шаг
// kStateStep); kState*Playing - реплика играет (рисуется ответ; когда голос
// отзвучал, ещё шаг и показывается соответствующий контейнер). Из kStateGreeting и
// kStateRefusal возврат в kStateQuestions по таймеру 3000 мс от mTimestamp.
class MenuInGameRadio : public Menu {
public:
    // Собеседник; mMode * 4 - первый вопрос режима от kBtnAskFirst
    enum : int {
        kModePolice    = 0,
        kModeMafia     = 1,
        kModeOpponent  = 2,
        kModeNeighbour = 3,
    };

    // mState; реплика собеседника проходит шаги kStatePending -> kStatePlaying -> итог
    enum : int {
        kStateGreeting           = 0,
        kStateQuestions          = 1,
        kStateDeal               = 2, // сумма взятки или счёт техпомощи
        kStateTruckChoice        = 3,
        kStateRefusal            = 4,
        kStateStep               = 10,
        kStatePlaying            = kStateStep,
        kStatePending            = 2 * kStateStep,
        kStateDealPlaying        = kStatePlaying + kStateDeal,
        kStateTruckChoicePlaying = kStatePlaying + kStateTruckChoice,
        kStateRefusalPlaying     = kStatePlaying + kStateRefusal,
        kStateDealPending        = kStatePending + kStateDeal,
        kStateTruckChoicePending = kStatePending + kStateTruckChoice,
        kStateRefusalPending     = kStatePending + kStateRefusal,
    };

    // id спрайтов меню; кнопки вопросов - kBtnAskFirst + mMode * 4 + номер
    enum : int {
        kBtnTruckNext          = 120,
        kBtnTruckPrev          = 121,
        kBtnTruckColor         = 122,
        kBtnAskFirst           = 190,
        kBtnPoliceAsk1         = 190,
        kBtnPoliceAsk2         = 191,
        kBtnPoliceAsk3         = 192,
        kBtnPoliceAsk4         = 193,
        kBtnMafiaAsk1          = 194,
        kBtnMafiaAsk2          = 195,
        kBtnMafiaNeedTruck     = 196,
        kBtnMafiaAsk4          = 197,
        kBtnOpponentAsk1       = 198,
        kBtnOpponentAsk2       = 199,
        kBtnOpponentAsk3       = 200,
        kBtnNeighbourRoadHelp  = 202,
        kBtnNeighbourNeedTruck = 203,
        kBtnNeighbourAsk3      = 204,
        kBtnAskLast            = 205,
        kBtnDealOk             = 206,
        kBtnDealCancel         = 207,
    };

private:
    int mMode;                           // kMode*
    int mState {};                       // kState*
    int mTruckScrollDir {1};             // направление прокрутки грузовика
    Sprite* mCurrentButton {};           // активная кнопка-вопрос
    SpriteContainer* mAskContainer;      // контейнер кнопок-вопросов
    SpriteContainer* mOkCancelContainer; // контейнер ok/canc
    SpriteContainer* mTruckContainer {}; // выбор грузовика (0 у mode 0/2)
    Texture* mTexAnswer1;                // текстура ответа 1
    Texture* mTexAnswerCost;             // текстура ответа "цена"
    Texture* mTexAnswer3 {};             // текстура ответа 3 (0 у mode 0/1)
    double mBribeSum {};                 // сумма взятки
    double mTimestamp {};                // метка GameTimeMs
    PlayerId mPartner;                   // собеседник; ctor: gPlayersPool.end() ("игрока нет")
    Mask* mTruckMasks[108] {};           // маски грузовиков 27x4 (mode 1/3)
    int mTruckIndex {};                  // индекс грузовика 0..26
    int mColorIndex {};                  // индекс расцветки 0..3
    VehicleOfferInfo mTruckOffer {};     // предложение дилера по выбранной модели
    Texture* mTexBadge[4] {};            // бейджи pol/maf/opp/nei
    Texture* mTexPlayer[4] {};           // фото игрока pol/maf/opp/nei
    int mActionCode {};                  // код действия (маска из kRadioActionCodes)
    int mAnswerAvail[4] {};              // "взятка возможна" по вопросам
    Sound* mVoice[5] {};                 // реплики собеседника: [0] приветствие,
                                         // [1] отказ/цена, [2] мафия, [4] прочие
                                         // ([3] не читается)
    Sound* mVoiceBank[8] {};             // реплики игрока: [0..3] по вопросу,
                                         // [4]/[5] ok/canc режима 2, [6]/[7] то же
                                         // в состоянии 3
    Sound* mCurrentVoice {};             // играющий сейчас голос

    // Общий хвост всех выходов "меню отпускает управление -> игра": отпустить
    // мир, вернуть себе активность, Preload игры, курсор, FFB.
    void LeaveToGame();

public:
    MenuInGameRadio(ScreenElement* screen, int mode); // 0x523200

    // 0x524AC0 - открыть диалог с игроком player: голоса по
    // режиму и полу, доступность вопросов, фото собеседника.
    void OpenWithPlayer(PlayerId player);

    int ProcessEvents(void* controllerData) override; // 0x526380
    void UpdateMenu() override;
    int RenderMenu(GfxSurface* data) override;        // 0x5251E0
    void SpriteClicked(int spriteId) override;        // 0x5244C0
};

// Четыре экземпляра диалога по режимам (InitInGameMenus).
inline MenuInGameRadio* gMenuInGameRadioPolice   = nullptr; // 0x6CECFC
inline MenuInGameRadio* gMenuInGameRadioMafia    = nullptr; // 0x6CED00
inline MenuInGameRadio* gMenuInGameRadioOpponent = nullptr; // 0x6CED04
inline MenuInGameRadio* gMenuInGameRadioNeighbor = nullptr; // 0x6CED08
