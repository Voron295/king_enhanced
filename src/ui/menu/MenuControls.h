#pragma once
#include "MainMenuElement.h"
#include "input/InputCodes.h"

class TheGame;

// Режим записи/воспроизведения реплея
enum RecordPlayState : int32 {
    kRecordOff      = 0,
    kRecordOn       = 1,
    kReplayPlayback = 2,
};

class MenuControls : public MainMenuElement {
public:
    // id спрайтов меню
    enum : int {
        kBtnDefaults   = 141,
        kBtnPrevDevice = 142,
        kBtnNextDevice = 143,
    };
    // Строка привязки действия GameAction: kBtnBindingFirst + действие
    static constexpr int kBtnBindingFirst = 1000;

protected:
    // Текущие значения осей устройства по слотам (со знаком инверсии);
    // UpdateMenu обновляет их каждый кадр
    double mAxisValues[input::kAxisSlotCount] {};
    // Опорные значения осей: отклонение от них назначает ось действию
    double mAxisBase[input::kAxisSlotCount] {};
    // Кнопки устройства (input::DeviceKeyCode), нажатые в прошлом кадре
    bool mDeviceKeyPrev[input::kDeviceKeyCount] {};
    int mAxisCaptured {}; // ось назначена в этом кадре: опорные значения сбрасываются
    int mEditedSlot {-1}; // действие, ждущее новой привязки (-1 - нет); его строка мигает
    int m_dwCurrentInputId_ {};
    SpriteContainer* m_pSpriteControlsContainer;
    // Основная привязка каждого из 47 управляющих действий: коды
    // клавиатуры и мыши (input/InputCodes.h), -1 - не назначено.
    int mBindings[47] {};
    // Альтернативная (вторая) привязка тех же 47 действий: коды
    // устройства - кнопки и оси джойстика или геймпада
    int mBindingsAlt[47] {};
    // Бэкап обеих групп (94 dword = 0x178 байт) для отката по Cancel;
    // этот же блок целиком пишется в профиль водителя (WriteControlsToProfile)
    int mBindingsBackup[94] {};
    int mInputId {};
    // Открытые панели паузы HUD: F2 - рейтинг водителя (в сети - результаты),
    // F3 - состояние игрока и машины, F1 - таблица управления
    int32 mHudRatingPanelOpen {};
    int32 mHudStatusPanelOpen {};
    int m_bMapShowState {};
    int32 mHudControlsPanelOpen {};
    int m_pRecordPlayState {kRecordOff};
    int arcar_ini;
    int cartruck_ini;
    // Режим сетевой сессии: 0 - одиночная игра, 1 - мультиплеер-хост
    // (MenuHost "создать" + InitMultiplayer), 2 - мультиплеер-клиент
    // (MenuMultiplayer "подключиться"). Определяет спавн TaskTrafficLight (клиент
    // получает светофоры по сети), выбор ENV/MENV/MTR-ресурсов, режим посадки
    // камеры при attach. Светофоры спавнятся при mode == 0 или 1: отрицательный
    // режим их не спавнит.
    int mMultiplayerMode {};
    int m_bShowDemo {};
    int m_bEnableMusic;
    int m_dwInstallMode {};
    int vmode_ini;
    TheGame* m_pTheGame {};

public:
    MenuControls(ScreenElement* a2);
    ~MenuControls();

    Sprite* CreateTextButton(const char* text, int id);

    int GetInstallMode() const { return m_dwInstallMode; }
    void SetInstallMode(int mode) { m_dwInstallMode = mode; }
    int GetVmodeIni() const { return vmode_ini; }
    // Пишет Viewer::Run при смене режима вида из кабины.
    void SetVmodeIni(int v) { vmode_ini = v; }
    int GetArcarIni() const { return arcar_ini; }
    void SetArcarIni(int v) { arcar_ini = v; }
    int GetCartruckIni() const { return cartruck_ini; }
    void SetCartruckIni(int v) { cartruck_ini = v; }
    int GetMultiplayerMode() const { return mMultiplayerMode; }
    int GetEnableMusic() const { return m_bEnableMusic; }
    void SetMultiplayerMode(int mode) { mMultiplayerMode = mode; }
    // Номер текущего устройства ввода (0 - клавиатура)
    int GetInputId() const { return mInputId; }
    // Выбрать устройство ввода и взять его привязки по умолчанию, без чтения профиля
    void SelectDeviceWithDefaults(int32 id);
    TheGame* GetTheGame() const { return m_pTheGame; }
    // Сбрасывается в null при выходе из игры (RestoreGraphicsForMainMenu)
    void SetTheGame(TheGame* game) { m_pTheGame = game; }
    // RecordPlayState. При kReplayPlayback потребители обязаны брать время из
    // игры, а не из timeGetTime, иначе реплей недетерминирован.
    int GetRecordPlayState() const { return m_pRecordPlayState; }
    void SetRecordPlayState(int v) { m_pRecordPlayState = v; }

    // Открытая панель HUD закрывает паузу (MenuInGamePause::Preload)
    bool IsAnyHudPanelOpen() const { return mHudRatingPanelOpen || mHudStatusPanelOpen || mHudControlsPanelOpen; }
    bool IsHudControlsPanelOpen() const { return mHudControlsPanelOpen != 0; }
    bool IsHudRatingPanelOpen() const { return mHudRatingPanelOpen != 0; }
    bool IsHudStatusPanelOpen() const { return mHudStatusPanelOpen != 0; }
    void SetHudControlsPanelOpen(bool open) { mHudControlsPanelOpen = open ? 1 : 0; }
    void SetHudRatingPanelOpen(bool open) { mHudRatingPanelOpen = open ? 1 : 0; }
    void SetHudStatusPanelOpen(bool open) { mHudStatusPanelOpen = open ? 1 : 0; }
    int GetMapShowState() const { return m_bMapShowState; }
    // Контейнер строк экрана привязок: его дети дают панели F1 список действий
    // (SpriteId = 1000 + слот привязки), а текст спрайта - подпись действия.
    SpriteContainer* GetControlsContainer() const { return m_pSpriteControlsContainer; }
    int GetBinding(int index) const { return mBindings[index]; }
    void CloseHudPanels() {
        mHudRatingPanelOpen   = 0;
        mHudStatusPanelOpen   = 0;
        mHudControlsPanelOpen = 0;
    }
    void SetMapShowState(int v) { m_bMapShowState = v; }

    void Preload() override;
    int ProcessEvents(void* controllerData) override;

    // sprite overrides
    void UpdateMenu() override;
    int RenderMenu(GfxSurface* data) override;
    void SpriteClicked(int spriteId) override;

    // Привязки и docfile-профиль водителя (обе зовутся и из MenuDriver):
    // 0x513410 - прочитать привязки из профиля (или залить дефолты, если версия не та)
    void WriteControlsToProfile();
    // 0x513560 - записать текущие привязки в поток текущего устройства ввода
    void WriteControlsToProfile_();

private:
    // Хелперы рантайм-таблиц ввода:
    int MapKeyToControl(int keyId); // 0x5151D0 - слот привязки для нажатой клавиши (>=0) или -1
    // Назначить действию mEditedSlot нажатую кнопку или отклонённую ось устройства
    int32 CaptureDeviceInput();
    void RebuildControlsList(); // 0x514710 - применить привязки к рантайм-таблицам ввода
    void ResetControlBinding(); // 0x5137B0 - перечитать привязки из рантайм-таблиц
    // Переключить устройство ввода (переинициализация устройства + профиль)
    void SwitchInputDevice(int deviceId);
};

extern MenuControls* gMenuControls;

// 0x675470 - имена клавиш по коду привязки (nullptr - код не назначаем).
// Ячейки 37..40 (стрелки) конструктор MenuControls подменяет глифами
// кастомного шрифта. Таблицу читает и панель F1 внутриигрового HUD.
inline constexpr int32 kKeyNameCount = input::kKeyEntryCount;
extern const char* gKeyNames[kKeyNameCount];

// Имя кода привязки; nullptr - нет имени или код вне таблицы
inline const char* GetKeyName(int32 code) {
    return code >= 0 && code < kKeyNameCount ? gKeyNames[code] : nullptr;
}
