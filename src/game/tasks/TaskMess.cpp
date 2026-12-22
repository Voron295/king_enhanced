#include "game/tasks/TaskMess.h"

#include "audio/Sound.h"
#include "game/core/SceneElement.h" // GetDepthModeForRes
#include "game/core/TheGame.h"
#include "game/world/NamedResourceStorage.h"
#include "input/InputDeviceRecord.h"
#include "input/InputManager.h"
#include "net/InetMessage.h"
#include "net/NetSession.h"
#include "ui/menu/MenuControls.h"

#include <cstring>
#include <string>

TaskMess* gTaskMess = nullptr; // 0x6F3450

namespace {

// Клавиша в тексте подсказки mess.txt и действие, которое она называет
struct KeyHintToken {
    const char* mText;
    int32 mAction;
};

// Длинные варианты раньше коротких: "<->" - хвост "Num<+>/<->". Русский mess.txt - в cp1251:
// "<пробел>", "плюс", "минус"; слова заменяются только целиком
constexpr KeyHintToken kKeyHintTokens[] = {
    {"Num <+>", kActionBuy},
    {"Num<+>", kActionBuy},
    {"Num <->", kActionSell},
    {"Num<->", kActionSell},
    {"<Space Bar>", kActionStartEngine},
    {"<\xEF\xF0\xEE\xE1\xE5\xEB>", kActionStartEngine},
    {"\xEC\xE8\xED\xF3\xF1", kActionSell},
    {"\xEF\xEB\xFE\xF1", kActionBuy},
    {"<+>", kActionBuy},
    {"<->", kActionSell},
};

// Буква латиницы или кириллицы cp1251 (А-я, Ё, ё)
bool IsHintLetter(char c) {
    const uint8 code = static_cast<uint8>(c);
    return (code >= 'A' && code <= 'Z') || (code >= 'a' && code <= 'z') || code >= 0xC0 || code == 0xA8 || code == 0xB8;
}

} // namespace

// Текст с клавишами по текущим привязкам; клавиша по умолчанию и клавиша без имени
// остаются как в тексте
std::string BindKeyHints(const char* text) {
    std::string out;
    if (!text) {
        return out;
    }
    const char* const start = text;
    while (*text) {
        bool replaced = false;
        for (const KeyHintToken& token : kKeyHintTokens) {
            const size_t len = strlen(token.mText);
            if (strncmp(text, token.mText, len) != 0) {
                continue;
            }
            // Слово - только целиком: "плюс" внутри другого слова не клавиша
            const bool cutBefore = IsHintLetter(token.mText[0]) && text != start && IsHintLetter(text[-1]);
            const bool cutAfter  = IsHintLetter(token.mText[len - 1]) && IsHintLetter(text[len]);
            if (cutBefore || cutAfter) {
                continue;
            }
            const int32 defaultKey = InputDeviceRecord::GetDefaultKey(token.mAction);
            const int32 key        = gMenuControls ? gMenuControls->GetBinding(token.mAction) : defaultKey;
            const char* const name = key != defaultKey ? GetKeyName(key) : nullptr;
            out += name ? std::string("<") + name + ">" : std::string(token.mText);
            text += len;
            replaced = true;
            break;
        }
        if (!replaced) {
            out += *text++;
        }
    }
    return out;
}

// 0x56AE80. Планирование (TaskManager::Add + Start) - внутри конструктора.
TaskMess::TaskMess(TheGame* game)
    : Task("mess", TaskPhase::kHud) {
    mTheGame = game;

    game->mTaskManager.Add(this);
    Task::Start();

    mMessTopTexture = NamedResourceStorage::GetByName<Texture>(
        GetDepthModeForRes() == kResDepth15 ? "m_15\\MessTop.txr" : "m_16\\MessTop.txr");
}

// 0x56AF40
TaskMess::~TaskMess() {
    if (gTaskMess == this) {
        gTaskMess = nullptr;
    }
    if (mMessageText) {
        ::operator delete(mMessageText);
    }
}

namespace {

// Пакет 951 - три байта, заполняются два; третий нулевой
void SendLoadedMark() {
    uint8 payload[3] = {};
    payload[0]       = static_cast<uint8>(gNetSession.mLobbySlot);
    InetMessage msg;
    msg.AddDataBlock(kNetMsgPlayerLoaded, payload, static_cast<int32>(sizeof(payload)));
    SendMessageToAllPlayers(msg.GetData(), msg.GetDataLength());
}

} // namespace

int32 TaskMess::GetState() const {
    if (mMessageState == kMessHint && mHintTick != mTheGame->mTaskManager.mTickCount) {
        return kMessNone;
    }
    return mMessageState;
}

// 0x56B980. Время берётся прямо из gTheGame->mTimePassed, без debug-заморозки GetGameTickCount.
void TaskMess::OnHud() {
    if (mRunCount < 2) {
        mShowStartMs = gTheGame->mTimePassed * 1000.0;
    }

    mMessageState     = GetState();
    const int32 state = mMessageState;
    if (state == kMessWaitServer) {
        SendLoadedMark();
    }
    // Победу сначала показывает ролик, экран игры на это время скрыт: овации - после него.
    // Без побед этот же экран показывает итог обычной доставки
    if (mOvationPending && (mTheGame->bFlags & ScreenElement::kScreenVisible) != 0) {
        mOvationPending  = false;
        Sound* const snd = NamedResourceStorage::GetByName<Sound>("ovationSound");
        if (snd && state == kMessRaceResult && mMessageArg > 0) {
            snd->Play(1.0f, 1.0f);
        }
    }
    if (state >= kMessLaps) {
        if (state == kMessRaceResult || state == kMessBanner) {
            if (gTheGame->mTimePassed * 1000.0 > mShowStartMs + 3000.0) {
                mMessageState = kMessNone;
            }
        } else if (gTheGame->mTimePassed * 1000.0 > mShowStartMs + 4000.0) {
            mMessageState = kMessNone;
        }
    }
}

// 0x56AF70. Отказ, если текущее сообщение kMessRaceResult или если новое состояние не выше
// текущего непустого и меньше kMessHint.
// Текст адресуется через глобал gTaskMess, а состояние и время - через this: на другом
// экземпляре текст уйдёт в gTaskMess; gTaskMess на ноль не проверяется.
int32 TaskMess::ShowMessage(int32 state, const char* message) {
    const int32 current = GetState();
    if (state >= current && current != kMessNone && state < kMessHint) {
        return 0;
    }
    if (current == kMessRaceResult) {
        return 0;
    }

    if (message) {
        if (gTaskMess->mMessageText) {
            ::operator delete(gTaskMess->mMessageText);
        }
        gTaskMess->mMessageText = static_cast<char*>(::operator new(strlen(message) + 1));
        strcpy(gTaskMess->mMessageText, message);
    }

    mMessageState   = state;
    mOvationPending = state == kMessRaceResult;
    mHintTick       = mTheGame->mTaskManager.mTickCount;
    mShowStartMs    = gTheGame->mTimePassed * 1000.0;
    return 1;
}

void ShowTaskMessage(int32 state, const char* text, int32 arg, int32 value) {
    if (gTaskMess && gTaskMess->ShowMessage(state, text)) {
        gTaskMess->mMessageArg   = arg;
        gTaskMess->mMessageValue = value;
    }
}
