#include "game/core/SyncGame.h"

#include "core/GameApp.h"
#include "core/GameClock.h"
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockRoom.h"
#include "game/blocks/BlockSpace.h"
#include "game/items/MovingBox.h"
#include "game/items/NetItem.h"
#include "game/vrstate/VrStateObj.h"
#include "game/world/GameModule.h"
#include "game/world/Room.h"
#include "io/FilePath.h"
#include "io/GameFile.h"
#include "io/Ini.h"
#include "math/Matrix.h"
#include "net/DpMessage.h"
#include "net/NetSession.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// 0x702FD8 - общий буфер разбора блоков 0x78 принятых сообщений; слот 55 отдаёт его слоту 53 как data
static char gNetBlockBuffer[0x4FDC] = {};

namespace {

// Теги потока записи реплея
const int32 kReplayFrameTag   = -16;   // 0xFFFFFFF0
const int32 kReplayMessageTag = -1;    // 0xFFFFFFFF
const int32 kReplayEndTag     = -256;  // 0xFFFFFF00
const int32 kReplayBeginTag   = -4096; // 0xFFFFF000
// Метка кадра старого формата (длина 4): номер кадра в младших 20 битах, секунды - выше
const int32 kPackedFrameMask = 0xFFFFF;
const int32 kPackedTimeShift = 20;

// Угол позы при смешивании: перенос разности через +-pi меняет её знак, и результат строится от нового угла
// target + d * t
float BlendReplayAngle(float target, double current, float t) {
    double d = target - current;
    if (d > 3.1415926) {
        d = 6.2831852 - d;
    }
    if (!(d >= -3.1415926)) {
        d = -6.2831852 - d;
    }
    return static_cast<float>(d * t + target);
}

// Комната из записи приходит вместе с позой своего кадра, а промежуточная поза
// пересекает переход раньше. Отставшая комната машины сбивает камеру в кабине:
// поиск её комнаты идёт от комнаты машины, и кадр рисуется без геометрии
void MoveReplayItemToPoseRoom(NetSyncRegistry* registry, int32 spaceId, const Vector3& from, const Vector3& to) {
    NetSyncNode* const node = registry->Find(spaceId - 1);
    if (!node || node->GetKind() != NetSyncNode::kKindItem || !node->GetTarget()) {
        return;
    }
    NetItem* const item      = static_cast<NetItem*>(node->GetTarget());
    BlockAnmObj* const block = item;
    if (block->mSpace != registry->FindTarget(spaceId)) {
        return;
    }
    BlockBase* const root = block->GetRoot();
    BlockRoom* const room = ResolveRoomForBoxSegment(static_cast<BlockContainer*>(root), &from, &to);
    if (!room || room == root) {
        return;
    }
    block->Remove();
    item->AttachToContainer(room, nullptr);
}

} // namespace

// 0x5C3ED0
SyncGame::SyncGame(Rect* rect)
    : GameBase(rect), mNetSyncRegistry(this), mNetSyncSendList(this) {
    if (gNetSession.mIsOn) {
        char path[64];
        IniReadString("ENV", "table", "net.cfg", path, 0x32, mConfigFileName);
        mSyncTablePath = new char[strlen(path) + 1];
        strcpy(mSyncTablePath, path);
    }
}

// 0x5C43D0
SyncGame::~SyncGame() {
    if (gNetSession.mIsOn) {
        delete[] mSyncTablePath;
    }
    ResetRecordAndReplay(); // teardown записи и реплея
}

// 0x5C48D0 (слот 31)
void SyncGame::PreLoadGame() {
    mNetSyncRegistry.Clear();
    mNetSyncSendList.Clear();
    GameBase::PreLoadGame();
}

// 0x5C4900 (слот 35). Очередь сливается с конца, счётчик уменьшается до разрушения пакета. Тело цикла обычно
// не исполняется: очередь каждый кадр сливает насос слота 54
void SyncGame::OnSessionEnd() {
    while (mOutgoingMessageCount > 0) {
        --mOutgoingMessageCount;
        InetMessage* const msg = mOutgoingMessages[mOutgoingMessageCount];
        if (msg) {
            delete msg;
        }
    }
    mReplayTimeMs = 0.0; // время воспроизведения реплея
    mSyncEnabled  = 1;
    mSendEnabled  = 1;   // гейт отправки пакетов (SendMsgToAllPlayers)
    GameBase::OnSessionEnd();
}

// 0x5C40F0 (слот 47). Второй токен строки на nullptr не проверяется
int SyncGame::LoadGameModuleFromFolder(char* subFolder, char* b3dName, char* resName) {
    GameBase::LoadGameModuleFromFolder(subFolder, b3dName, resName);
    if (!mSyncTablePath) {
        return 0;
    }
    FILE* const file = FilePath::OpenFile(mSyncTablePath, "r");
    if (!file) {
        return 0;
    }
    BlockBase* target = nullptr;
    while (!feof(file)) {
        char line[0x3C];
        fgets(line, 0x3C, file);
        char* cursor    = line;
        const char* tok = GameStrtok(&cursor);
        if (!tok) {
            continue;
        }
        const int32 id       = atoi(tok);
        const char* kindName = GameStrtok(&cursor);
        int32 kind           = 0;
        if (strcmp(kindName, "SPACE") == 0) {
            kind = NetSyncNode::kKindSpace;
        } else if (strcmp(kindName, "SWITCH") == 0) {
            kind = NetSyncNode::kKindSwitch;
        } else {
            continue;
        }
        const char* blockName = GameStrtok(&cursor);
        if (!blockName) {
            continue;
        }
        target                = BlockContainer::FindBlockByName(nullptr, blockName);
        const char* direction = GameStrtok(&cursor);
        if (!direction) {
            if (mGameModules->mRooms->GetSpace() == target) {
                mRenderFlags |= kRenderViewInRoomSpace;
            }
            mNetSyncRegistry.AddTyped(id, kind, target);
        } else if (strcmp(direction, "SEND") == 0) {
            mNetSyncSendList.AddTyped(id, kind, target);
        }
    }
    fclose(file);
    return 0;
}

// 0x5C40C0 (слот 48). Путь собирается здесь, и слот 47 склеивает его повторно в тот же статический буфер GetFullPath
int SyncGame::LoadGameModuleFromCurrentDir(char* b3dName) {
    return LoadGameModuleFromFolder(GetFullPath(".\\"), b3dName, nullptr);
}

// 0x5C42D0 (слот 51)
int SyncGame::UnloadModules() {
    UnloadAllModules();
    mCurrentRoom = nullptr;
    mNetSyncRegistry.Clear();
    mNetSyncSendList.Clear();
    return 0;
}

// 0x5C4300 - teardown подсистемы записи и реплея
void SyncGame::ResetRecordAndReplay() {
    if (!mReplayFile) {
        return;
    }
    if (mReplayRecording) {
        // Маркер конца записи: тег, длина 4, значение, длина ещё раз.
        WriteIntToFile(kReplayEndTag, mReplayFile);
        WriteIntToFile(4, mReplayFile);
        WriteIntToFile(mReplayFrameNumber, mReplayFile);
        WriteIntToFile(4, mReplayFile);
        mReplayRecording = 0;
    }
    fclose(mReplayFile);
    mReplayFile = nullptr;
}

// 0x5C35E0 - рассылка собранного пакета. Возврат никто не читает
int32 SyncGame::SendMsgToAllPlayers(InetMessage* msg) {
    int32 result = mSendEnabled;
    if (!result) {
        return result;
    }

    if (gNetSession.mIsOn) {
        SendMessageToAllPlayers(msg->GetData(), msg->GetDataLength());
    }

    if (!mReplayFile || !mReplayRecording) {
        return 0;
    }

    // Кадр реплея: маркер -1, длина, тело, длина ещё раз
    WriteIntToFile(-1, mReplayFile);
    WriteIntToFile(msg->GetDataLength(), mReplayFile);
    fwrite(msg->GetData(), msg->GetDataLength(), 1, mReplayFile);
    return WriteIntToFile(msg->GetDataLength(), mReplayFile);
}

// 0x5C4070 - постановка пакета в очередь отложенной отправки
void SyncGame::AddInetMessage(InetMessage* msg) {
    if (!msg) {
        return;
    }
    if (mOutgoingMessageCount >= 999) {
        delete msg;
        return;
    }
    mOutgoingMessages[mOutgoingMessageCount] = msg;
    mOutgoingMessageCount                    = mOutgoingMessageCount + 1;
}

// 0x5C4ED0 (слот 54). Рассылка и приём идут при включённой сети; без сети исполняются только запись
// и воспроизведение реплея
int SyncGame::PumpMessagesAndReplay() {
    InetMessage msg;
    DpMessage dp;
    dp.SetPlayerFrom(0);
    dp.SetSendTime(GameTimeMs());
    if (!mSyncEnabled) {
        return 0;
    }

    if (gNetSession.mIsOn || mReplayRecording) {
        mNetSyncSendList.Broadcast();
        if (mReplayRecording && mReplayFile) {
            WriteIntToFile(kReplayFrameTag, mReplayFile);
            WriteIntToFile(8, mReplayFile);
            ++mReplayFrameNumber;
            WriteIntToFile(mReplayFrameNumber, mReplayFile);
            WriteIntToFile(static_cast<int32>(mTimePassed * 1000.0), mReplayFile);
            WriteIntToFile(8, mReplayFile);
        }
    }

    // Слив очереди отложенной отправки с конца; счётчик уменьшается после
    // отправки, но до разрушения пакета
    while (mOutgoingMessageCount > 0) {
        SendMsgToAllPlayers(mOutgoingMessages[mOutgoingMessageCount - 1]);
        --mOutgoingMessageCount;
        InetMessage* const queued = mOutgoingMessages[mOutgoingMessageCount];
        if (queued) {
            delete queued;
        }
    }

    if (gNetSession.mIsOn && ReceiveMessageFromAny(&dp) == 0) {
        do {
            gNetSession.mCurrentPlayer = dp.GetPlayerFrom();
            if (dp.GetMsgType() == DpMessage::kMsgGamePacket) {
                msg.Init(dp.GetData(), dp.GetDataSize());
                if (msg.SeekToStart() == 0) {
                    do {
                        ApplyNetMessageBlock(&msg, 0, 0.0f);
                    } while (msg.SeekNext() == 0);
                }
                if (mReplayRecording && mReplayFile) {
                    WriteIntToFile(kReplayMessageTag, mReplayFile);
                    WriteIntToFile(msg.GetDataLength(), mReplayFile);
                    fwrite(msg.GetData(), msg.GetDataLength(), 1, mReplayFile);
                    WriteIntToFile(msg.GetDataLength(), mReplayFile);
                }
                if (!mSyncEnabled) {
                    break;
                }
            }
        } while (ReceiveMessageFromAny(&dp) == 0);
    }
    AdvanceNetPoses();

    return 0;
}

void SyncGame::UpdateNetSendDue() {
    const double interval = gNetSession.mSendIntervalMs;
    if (!gNetSession.mIsOn || mReplayRecording || interval <= 0.0) {
        mNetSendDue = true;
        return;
    }
    const double now = GameTimeMs();
    mNetSendDue      = now - mNetLastSendMs >= interval;
    if (!mNetSendDue) {
        return;
    }
    // После простоя шаг отсчитывается заново, иначе рассылка шла бы подряд, навёрстывая
    mNetLastSendMs = now - mNetLastSendMs >= 2.0 * interval ? now : mNetLastSendMs + interval;
}

namespace {

const double kNetPosePi = 3.14159265358979323846;

// Дальше этого расстояния предмет переставляется сразу: это перенос, не движение
const float kNetPoseSnapDistance = 20.0f;
const double kNetPoseMinStepMs   = 5.0;
const double kNetPoseMaxStepMs   = 250.0;

float BlendNetAngle(float from, float to, float t) {
    double d = static_cast<double>(to) - from;
    while (d > kNetPosePi) {
        d -= 2.0 * kNetPosePi;
    }
    while (d < -kNetPosePi) {
        d += 2.0 * kNetPosePi;
    }
    return static_cast<float>(from + d * t);
}

Matrix NetPoseMatrix(const float* pose) {
    return Matrix::FromPosAndRot(pose[0], pose[1], pose[2], pose[5], pose[4], pose[3]);
}

} // namespace

bool SyncGame::QueueNetPose(int32 id, const float* pose) {
    if (gNetSession.mSendIntervalMs <= 0.0) {
        return false;
    }
    NetSyncNode* const node = mNetSyncRegistry.Find(id);
    if (!node || node->GetKind() != 1 || !node->GetTarget()) {
        return false;
    }
    const double now      = GameTimeMs();
    NetPoseTrack& track   = mNetPoseTracks[id];
    const double lastStep = track.mArrivalMs > 0.0 ? now - track.mArrivalMs : 0.0;
    track.mArrivalMs      = now;

    if (!track.mHasShown) {
        Matrix current;
        static_cast<BlockSpace*>(node->GetTarget())->GetMatrix(current);
        double x, y, z, rX, rY, rZ;
        current.GetPosAndRot(&x, &y, &z, &rX, &rY, &rZ);
        track.mShown[0] = static_cast<float>(x);
        track.mShown[1] = static_cast<float>(y);
        track.mShown[2] = static_cast<float>(z);
        track.mShown[3] = static_cast<float>(rZ);
        track.mShown[4] = static_cast<float>(rY);
        track.mShown[5] = static_cast<float>(rX);
        track.mHasShown = true;
    }

    const float dx       = pose[0] - track.mShown[0];
    const float dy       = pose[1] - track.mShown[1];
    const float dz       = pose[2] - track.mShown[2];
    const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (lastStep <= 0.0 || lastStep > kNetPoseMaxStepMs || distance > kNetPoseSnapDistance) {
        std::copy(pose, pose + 6, track.mShown);
        track.mActive = false;
        return false;
    }

    std::copy(track.mShown, track.mShown + 6, track.mFrom);
    std::copy(pose, pose + 6, track.mTo);
    track.mStartMs    = now;
    track.mDurationMs = (std::max)(lastStep, kNetPoseMinStepMs);
    track.mActive     = true;
    return true;
}

void SyncGame::AdvanceNetPoses() {
    if (mNetPoseTracks.empty()) {
        return;
    }
    if (!gNetSession.mIsOn) {
        mNetPoseTracks.clear();
        return;
    }
    const double now = GameTimeMs();
    for (auto it = mNetPoseTracks.begin(); it != mNetPoseTracks.end();) {
        NetPoseTrack& track = it->second;
        if (!track.mActive) {
            ++it;
            continue;
        }
        const float t = static_cast<float>((std::min)(1.0, (now - track.mStartMs) / track.mDurationMs));
        float pose[6];
        for (int32 i = 0; i < 3; ++i) {
            pose[i] = track.mFrom[i] + (track.mTo[i] - track.mFrom[i]) * t;
        }
        for (int32 i = 3; i < 6; ++i) {
            pose[i] = BlendNetAngle(track.mFrom[i], track.mTo[i], t);
        }
        std::copy(pose, pose + 6, track.mShown);
        const Matrix matrix = NetPoseMatrix(pose);
        if (!mNetSyncRegistry.Apply(it->first, NetSyncNode::kKindSpace, &matrix, sizeof(Matrix))) {
            it = mNetPoseTracks.erase(it);
            continue;
        }
        // Дойдя до позы, предмет держит её до следующего обновления: его собственный
        // расчёт движения между обновлениями позу не уводит
        if (now - track.mArrivalMs > kNetPoseMaxStepMs) {
            track.mActive = false;
        }
        ++it;
    }
}

// Шаг воспроизведения записи. Идёт в начале кадра, до задач машин и камеры: позы
// записи и сглаживание камеры считаются по одному и тому же шагу времени
void SyncGame::AdvanceReplay() {
    if (!mSyncEnabled) {
        return;
    }
    if (mReplayPlaying && mReplayFile) {
        if (!(mReplayTimeMs < 0.0) && !(mReplayTimeMs > 0.0)) {
            ReplayPlayFrame(0, 0.0f);
        }
        int32 nextMs;
        if (!(fabs(mReplaySpeed) >= 1e-05) && mReplayStepRequest) {
            // Пауза: покадровый шаг на соседний кадр
            const int32 frameMs = ReplaySeekTime(static_cast<int32>(mReplayTimeMs), &nextMs);
            ReplayPlayFrame(0, 0.0f);
            if (mReplayStepRequest > 0) {
                mReplayTimeMs = nextMs + 1;
            } else {
                mReplayTimeMs = frameMs - 1;
            }
        } else {
            mReplayTimeMs       = mGlobalRate * mReplaySpeed * 1000.0 + mReplayTimeMs;
            const int32 frameMs = ReplaySeekTime(static_cast<int32>(mReplayTimeMs), &nextMs);
            ReplayPlayFrame(0, 0.0f);
            float t;
            if (frameMs > nextMs) {
                t = 0.0f;
            } else if (frameMs > mReplayTimeMs) {
                t = 0.0f;
            } else if (!(nextMs >= mReplayTimeMs)) {
                t = 1.0f;
            } else if (nextMs == frameMs) {
                t = 0.0f;
            } else {
                t = static_cast<float>((mReplayTimeMs - frameMs) / (nextMs - frameMs));
            }
            ReplayPlayFrame(1, t);
        }
        mReplayStepRequest = 0;
    }
}

// 0x5C4470 (слот 55). Для типов 0x2D/0x2A/0x78 возврат - результат NetSyncRegistry::Apply (у 0x78 при нуле -
// слот 53)
int SyncGame::ApplyNetMessageBlock(InetMessage* msg, int32 applyInterp, float t) {
    int tag;
    if (msg->GetBlockType(&tag) != 0) {
        return 0;
    }
    int type;
    switch (tag) {
        case InetMessage::kPoseBlock: {
            float pose[6];
            int subType;
            if (msg->ReadPoseBlock(&type, pose, &subType) != 0) {
                return 0;
            }
            Vector3 from;
            if (applyInterp) {
                BlockSpace* const space = static_cast<BlockSpace*>(mNetSyncRegistry.FindTarget(type));
                if (!space) {
                    return 1;
                }
                Matrix current;
                space->GetMatrix(current);
                from = current.pos;
                double x, y, z, rX, rY, rZ;
                current.GetPosAndRot(&x, &y, &z, &rX, &rY, &rZ);
                const double s = 1.0 - t;
                pose[0]        = static_cast<float>(s * x + pose[0] * static_cast<double>(t));
                pose[1]        = static_cast<float>(s * y + pose[1] * static_cast<double>(t));
                pose[2]        = static_cast<float>(s * z + pose[2] * static_cast<double>(t));
                pose[3]        = BlendReplayAngle(pose[3], rZ, t);
                pose[4]        = BlendReplayAngle(pose[4], rY, t);
                pose[5]        = BlendReplayAngle(pose[5], rX, t);
            }
            if (!applyInterp && !mReplayPlaying && gNetSession.mIsOn && QueueNetPose(type, pose)) {
                return 1;
            }
            // Углы в блоке лежат в обратном порядке: pose[3..5] = rZ, rY, rX
            Matrix matrix = Matrix::FromPosAndRot(pose[0], pose[1], pose[2], pose[5], pose[4], pose[3]);
            if (applyInterp) {
                MoveReplayItemToPoseRoom(&mNetSyncRegistry, type, from, matrix.pos);
            }
            return mNetSyncRegistry.Apply(type, NetSyncNode::kKindSpace, &matrix, sizeof(Matrix));
        }
        case InetMessage::kIntPairBlock: {
            int value;
            if (msg->ReadIntPairBlock(&type, &value) != 0) {
                return 0;
            }
            // На воспроизведении запись-предмет значение не принимает: вместо
            // этого выгружается его vr-объект
            if (mReplayPlaying) {
                NetSyncNode* const node = mNetSyncRegistry.Find(type);
                if (node && node->GetKind() == NetSyncNode::kKindItem) {
                    NetItem* const item = static_cast<NetItem*>(node->GetTarget());
                    if (item) {
                        VrStateObj* const obj = mModuleRegistry.GetById(item->mVrIndex);
                        if (obj) {
                            obj->Unload(&mModuleRegistry);
                        }
                    }
                    return 1;
                }
            }
            return mNetSyncRegistry.Apply(type, NetSyncNode::kKindInt, &value, 4);
        }
        case InetMessage::kIntFloatBlock: {
            float value;
            if (msg->ReadIntFloatBlock(&type, &value) != 0) {
                return 0;
            }
            const double wide = value;
            return mNetSyncRegistry.Apply(type, NetSyncNode::kKindDouble, &wide, 8);
        }
        case InetMessage::kDataBlock: {
            int size;
            if (msg->ReadDataBlock(&type, gNetBlockBuffer, sizeof(gNetBlockBuffer), &size) != 0) {
                return 0;
            }
            // Комната предмета из следующего кадра записи не применяется: смена комнаты
            // раньше позы оставила бы предмет в комнате, где его ещё нет. Остальные
            // данные - разовые события (рождение, видимость предмета): кадр записи
            // бывает прочитан только как следующий, и пропуск потерял бы их
            if (applyInterp) {
                const NetSyncNode* const node = mNetSyncRegistry.Find(type);
                if (node && node->GetKind() == NetSyncNode::kKindCallback) {
                    return 1;
                }
            }
            const int applied = mNetSyncRegistry.Apply(type, NetSyncNode::kKindData, gNetBlockBuffer, size);
            if (applied) {
                return applied;
            }
            return ProcessNetMessage(type, gNetBlockBuffer, size);
        }
        default:
            return 0;
    }
}

// 0x5C4970
int32 SyncGame::ReplayStepFrame(int32 forward) {
    FILE* const file  = mReplayFile;
    const int32 start = ftell(file);
    if (forward) {
        int32 tag = ReadIntFromFile(file);
        while (tag != kReplayFrameTag) {
            if (tag == kReplayEndTag) {
                fseek(file, start, SEEK_SET);
                return -1;
            }
            if (tag == kReplayMessageTag) {
                ReplayApplyMessage(0, 0.0f);
            } else {
                const int32 skip = ReadIntFromFile(file) + 4;
                fseek(file, ftell(file) + skip, SEEK_SET);
            }
            tag = ReadIntFromFile(file);
        }
        if (ReadIntFromFile(file) == 4) {
            const int32 packed = ReadIntFromFile(file);
            mReplayFrameNumber = packed & kPackedFrameMask;
            ReadIntFromFile(file);
            return (packed >> kPackedTimeShift) * 1000;
        }
        mReplayFrameNumber = ReadIntFromFile(file);
        const int32 timeMs = ReadIntFromFile(file);
        ReadIntFromFile(file);
        return timeMs;
    }

    // Назад: хвостовая длина метки кадра, перед которой стоит позиция
    fseek(file, ftell(file) - 4, SEEK_SET);
    int32 timeMs;
    int32 recordStart;
    if (ReadIntFromFile(file) == 4) {
        fseek(file, ftell(file) - 8, SEEK_SET);
        const int32 packed = ReadIntFromFile(file);
        mReplayFrameNumber = packed & kPackedFrameMask;
        timeMs             = (packed >> kPackedTimeShift) * 1000;
        recordStart        = ftell(file) - 0x10;
    } else {
        fseek(file, ftell(file) - 0xC, SEEK_SET);
        mReplayFrameNumber = ReadIntFromFile(file);
        timeMs             = ReadIntFromFile(file);
        recordStart        = ftell(file) - 0x14;
    }
    fseek(file, recordStart, SEEK_SET);

    // Шаг на запись назад по её хвостовой длине; сообщения на пути
    // применяются (чтение вперёд), затем позиция отматывается обратно
    int32 back = ReadIntFromFile(file) + 0xC;
    fseek(file, ftell(file) - back, SEEK_SET);
    int32 tag = ReadIntFromFile(file);
    while (tag != kReplayFrameTag) {
        if (tag == kReplayBeginTag) {
            fseek(file, ftell(file) + back - 4, SEEK_SET);
            return -1;
        }
        if (tag == kReplayMessageTag) {
            const int32 pos = ftell(file);
            ReplayApplyMessage(0, 0.0f);
            fseek(file, pos - 8, SEEK_SET);
        } else {
            fseek(file, ftell(file) - 8, SEEK_SET);
        }
        back = ReadIntFromFile(file) + 0xC;
        fseek(file, ftell(file) - back, SEEK_SET);
        tag = ReadIntFromFile(file);
    }
    fseek(file, ftell(file) + back - 4, SEEK_SET);
    return timeMs;
}

// 0x5C4C10. Направление поиска выбирается по первому соседнему кадру; при шаге вперёд позиция файла
// возвращается к началу последнего пройденного кадра
int32 SyncGame::ReplaySeekTime(int32 targetMs, int32* nextMs) {
    FILE* const file = mReplayFile;
    int32 rewindPos  = ftell(file);
    int32 frameMs    = ReplayStepFrame(1);
    if (frameMs == -1) {
        frameMs = ReplayStepFrame(0);
    }
    const int32 dir = frameMs >= targetMs ? -1 : 1;
    int32 prevMs    = frameMs;
    for (;;) {
        const int32 pos = ftell(file);
        if (dir == 1) {
            const int32 ms = ReplayStepFrame(1);
            if (ms == -1) {
                *nextMs = prevMs;
                return prevMs;
            }
            if (ms > targetMs) {
                *nextMs = ms;
                fseek(file, rewindPos, SEEK_SET);
                return prevMs;
            }
            rewindPos = pos;
            prevMs    = ms;
        } else {
            const int32 ms = ReplayStepFrame(0);
            if (ms == -1) {
                *nextMs = prevMs;
                return prevMs;
            }
            if (ms < targetMs) {
                *nextMs = prevMs;
                return ms;
            }
            rewindPos = pos;
            prevMs    = ms;
        }
    }
}

// 0x5C4CF0
void SyncGame::ReplayApplyMessage(int32 applyInterp, float t) {
    const int32 size = ReadIntFromFile(mReplayFile);
    if (size < 0 || size > 1000000) {
        LogError("Animation history by frame has too long size", nullptr);
    }
    char* const buffer = static_cast<char*>(operator new(size));
    fread(buffer, size, 1, mReplayFile);
    ReadIntFromFile(mReplayFile);

    InetMessage msg;
    msg.Init(buffer, size);
    if (msg.SeekToStart() == 0) {
        do {
            ApplyNetMessageBlock(&msg, applyInterp, t);
        } while (msg.SeekNext() == 0);
    }
    operator delete(buffer);
}

// 0x5C4DE0
void SyncGame::ReplayPlayFrame(int32 applyInterp, float t) {
    FILE* const file  = mReplayFile;
    const int32 start = ftell(file);
    int32 tag         = ReadIntFromFile(file);
    while (tag != kReplayFrameTag) {
        if (tag == kReplayEndTag) {
            fseek(file, start, SEEK_SET);
            return;
        }
        if (tag == kReplayMessageTag) {
            ReplayApplyMessage(applyInterp, t);
        } else {
            const int32 skip = ReadIntFromFile(file) + 4;
            fseek(file, ftell(file) + skip, SEEK_SET);
        }
        tag = ReadIntFromFile(file);
    }
    if (ReadIntFromFile(file) == 4) {
        // Номер кадра старой метки сводится к 0/1, маска kPackedFrameMask не применяется
        mReplayFrameNumber = ReadIntFromFile(file) != 0 ? 1 : 0;
        ReadIntFromFile(file);
    } else {
        mReplayFrameNumber = ReadIntFromFile(file);
        ReadIntFromFile(file);
        ReadIntFromFile(file);
    }
}
