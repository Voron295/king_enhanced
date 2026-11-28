#include "game/effects/particles/TaskParticles.h"

#include "core/KingRand.h"
#include "game/core/TheGame.h"
#include "game/effects/AEffects.h"
#include "game/effects/blasts/ThrowLamp.h"
#include "game/tasks/TaskManager.h"
#include "game/world/GameModule.h"
#include "math/EngineAxes.h"

#include <cmath>
#include <cstring>

namespace {

// Буфер вершин на 8193 записи: одна лишняя в хвосте
const int32 kVertexCount = 0x2001;

// Пул узлов: 256 штук
const int32 kParticleCount = 0x100;

// --- константы кадрового прогона ---

// Ресурс частицы в секундах: у вторичной искры (mTypeFlag != 0) - 0.3, у носителя - 1.0
const float kSparkLifetime   = 0.3f;
const float kCarrierLifetime = 1.0f;

// Шкалы rand - самостоятельные константы: вывод умножением от kKingRandScale дал бы
// расхождение в 1 ULP
const float kRandPercent = 100.0f / 32767.0f; // проценты 0..100
const float kRandBurst   = 5.0f / 32767.0f;   // 0..4 после усечения

const float kBurstChance  = 70.0f;            // порог всплеска (30% случаев)
const float kProfileSplit = 50.0f;            // монетка цветового профиля
const float kLifeDecay    = 0.95f;            // доля mGlobalRate за кадр
const float kHalf         = 0.5f;             // g*t^2/2

// Вектор гравитации искр
Vector3 gParticleGravity = {0.0f, 0.0f, -4.80999994f};

// Два цветовых профиля искры по три ключа (start/mid/end); ключ - четыре float A,R,G,B
typedef float ColorKey[4];

// Профиль A (берётся при "процентах" < 50): доли n/255, альфа в конце уходит в 0
ColorKey gSparkColorAStart = {1.0f, 1.0f, 0.952941179f, 0.800000012f};
ColorKey gSparkColorAMid   = {1.0f, 1.0f, 0.874509811f, 0.498039216f};
ColorKey gSparkColorAEnd   = {0.0f, 0.968627453f, 0.760784328f, 0.192156866f};
// Профиль B (>= 50): стартует чистым белым
ColorKey gSparkColorBStart = {1.0f, 1.0f, 1.0f, 1.0f};
ColorKey gSparkColorBMid   = {1.0f, 1.0f, 0.941176474f, 0.745098054f};
ColorKey gSparkColorBEnd   = {0.0f, 0.996078432f, 0.768627465f, 0.466666669f};

void CopyColorKey(float* dst, const float* src) {
    for (int32 i = 0; i < 4; ++i) {
        dst[i] = src[i];
    }
}

// --- константы эмиттера ---

// Размах первого бурста: разность двух выборок rand умножается на 4, проекции лежат
// в [-4..4] до знакового клампа
const float kBurstSpread = 4.0f;

// Доли count, задающие число узлов в каждом бурсте
const float kPrimaryRate   = 0.2f; // первый бурст
const float kSecondaryRate = 0.8f; // второй бурст

// Раствор конуса второго бурста растёт с count: spread = count*0.04 + 1
const float kSpreadGain = 0.04f;

// Потолок продольного множителя второго бурста
const float kScaleCap = 1.5f;

// Параметры вспышки ThrowLamp в точке удара
const float kLampGain     = 0.01f; // яркость = count*0.01
const float kLampLifetime = 0.5f;
const float kLampAtten2   = 0.08f;

const double kUnitAbs = 1.0;

// Знаковый кламп случайной проекции, без округления до float.
// По модулю меньше 1.0 и NaN - к +-1: плюс единицу получает только положительное, ноль и NaN - -1
double SignClamp(double v) {
    if (!(std::fabs(v) >= kUnitAbs)) {
        return v > 0.0f ? 1.0 : -1.0;
    }
    return v;
}

} // namespace

// 0x5933D0 - имя блока и задачи "Particles" с большой буквы. TaskManager берётся из аргумента
TaskParticles::TaskParticles(TheGame* game)
    : Task(kTaskIdEffects, "Particles"), TaskParticlesBlock("Particles") {
    mVertices = new scene3d::ColorVertex[kVertexCount];

    mPoolBase = new ParticleNode[kParticleCount];

    // Пул зануляется целиком, включая поля, которых ctor узла не трогает
    memset(mPoolBase, 0, sizeof(ParticleNode) * kParticleCount);

    // Free-список: 255 звеньев вперёд, у последнего узла mNext = 0
    for (int32 i = 0; i < kParticleCount - 1; ++i) {
        mPoolBase[i].mNext = &mPoolBase[i + 1];
    }
    mPoolBase[kParticleCount - 1].mNext = nullptr;

    mFreeList   = mPoolBase;
    mActiveList = nullptr;

    // Блок вешается на передний план сцены
    if (game->mForegroundObject) {
        game->mForegroundObject->AddBlock(0, static_cast<TaskParticlesBlock*>(this));
    }

    // Материал искр из модуля "common"; при промахе поле остаётся нулём
    GameModule* const module = game->FindGameModule("common");
    mMaterial                = GetMaterialByName("zero", module);

    mTheGame = game;
    game->mTaskManager.Add(this);
    Task::Activate(1);
}

// 0x593610 - RemoveFromManager зовётся и здесь, и из ~Task; операция идемпотентна
TaskParticles::~TaskParticles() {
    if (gTaskParticles == this) {
        gTaskParticles = nullptr;
    }
    delete[] mVertices;
    delete[] mPoolBase;

    // Снять блок с дерева переднего плана
    BlockBase::Remove();
    Task::RemoveFromManager();
    ThrowLamp::DestroyAll();
}

// 0x5936C0 - эмиттер искр удара. Ортогональная тройка вокруг вектора удара: опорная ось
// мирового базиса (right при вертикальном ударе, иначе up) и два векторных произведения.
// Затем два бурста носителей (mTypeFlag = 0, живут секунду и при смерти рассыпаются вторичными
// искрами в Process) и вспышка света. Предел первого бурста считается от неокруглённого count,
// второго и яркость вспышки - от count, округлённого до float.
// Третий знаковый кламп первого бурста применён повторно ко второй проекции:
// проекция на ось up уходит в скорость без клампа
void TaskParticles::Emit(const Vector3* pos, const Vector3* velocity, uint32 count) {
    // Пул исчерпан - выходим целиком, вспышка света тоже не ставится
    if (!mFreeList) {
        return;
    }

    // Вертикальный удар (x и y нулевые, или NaN) не даёт векторного произведения с up,
    // поэтому опорной осью для него берут right
    const bool vertical  = !(velocity->x != 0.0f) && !(velocity->y != 0.0f);
    const Vector3 cross0 = velocity->Cross(vertical ? gWorldRight : gWorldUp);
    const Vector3 axisA  = cross0.Normalized();

    const Vector3 axisB = velocity->Cross(axisA).Normalized();

    // Второй бурст читает эту копию вектора удара
    const Vector3 velSnap = *velocity;

    // count расширяется беззнаково; множитель 0.2 применяется к неокруглённому значению
    const float countF = (float)(double)count;
    const float limit1 = (float)((double)count * (double)kPrimaryRate);

    int32 spawned = 0;
    // В цикл входят и при NaN-пределе
    if (!(0.0f >= limit1)) {
        do {
            ParticleNode* const node = AllocNode();
            if (!node) {
                break;
            }

            // Три случайные проекции - разность двух выборок rand; вычитаемое округлено до float,
            // уменьшаемое нет
            const float r0 = (float)(VisualRand() * (double)kKingRandScale);
            const float s1 =
                (float)((VisualRand() * (double)kKingRandScale - (double)r0) * (double)kBurstSpread);
            const float r1 = (float)(VisualRand() * (double)kKingRandScale);
            const float s2 =
                (float)((VisualRand() * (double)kKingRandScale - (double)r1) * (double)kBurstSpread);
            const float r2 = (float)(VisualRand() * (double)kKingRandScale);
            const float s3 =
                (float)((VisualRand() * (double)kKingRandScale - (double)r2) * (double)kBurstSpread);

            const double dirRight = SignClamp(s1);
            double dirFront       = SignClamp(s2);
            // Кламп повторно идёт по dirFront, а не по третьей проекции: s3 уходит в ось up без клампа
            dirFront = SignClamp(dirFront);

            node->mV0       = gWorldRight * (float)dirRight + gWorldFront * (float)dirFront + gWorldUp * s3;
            node->mVelocity = node->mV0;

            // Носитель дрейфа не имеет
            node->mDrift     = gZeroVector;
            node->mOrigin    = *pos;
            node->mRenderPos = *pos;
            node->mTypeFlag  = 0;
            node->mSpawnTime = (float)mTheGame->mTimePassed;

            // Монетка цветового профиля - та же, что у вторичных искр
            if (!(VisualRand() * (double)kRandPercent >= kProfileSplit)) {
                CopyColorKey(node->mColorKey0, gSparkColorAStart);
                CopyColorKey(node->mColorKey1, gSparkColorAMid);
                CopyColorKey(node->mColorKey2, gSparkColorAEnd);
            } else {
                CopyColorKey(node->mColorKey0, gSparkColorBStart);
                CopyColorKey(node->mColorKey1, gSparkColorBMid);
                CopyColorKey(node->mColorKey2, gSparkColorBEnd);
            }

            ++spawned;
            node->mLife = 1.0f;
            // Сравнение в double, NaN продолжает цикл
        } while (!((double)spawned >= (double)limit1));
    }

    // Второй бурст: конус вокруг самого вектора удара; обе величины от округлённого countF
    spawned            = 0;
    const float spread = (float)((double)countF * (double)kSpreadGain + 1.0f);
    const float limit2 = (float)((double)countF * (double)kSecondaryRate);

    if (!(0.0f >= limit2)) {
        do {
            ParticleNode* const node = AllocNode();
            if (!node) {
                break;
            }

            const float r0 = (float)(VisualRand() * (double)kKingRandScale);
            const float s1 =
                (float)((VisualRand() * (double)kKingRandScale - (double)r0) * (double)spread);
            const float r1 = (float)(VisualRand() * (double)kKingRandScale);
            const float s2 =
                (float)((VisualRand() * (double)kKingRandScale - (double)r1) * (double)spread);
            // Продольный множитель 1..2 (одно слагаемое, а не разность)
            float lenScale = (float)(VisualRand() * (double)kKingRandScale + 1.0f);

            const double dirA = SignClamp(s1);
            const double dirB = SignClamp(s2);
            // Режется только упорядоченное больше
            if (lenScale > kScaleCap) {
                lenScale = kScaleCap;
            }

            node->mV0       = axisA * (float)dirA + axisB * (float)dirB + velSnap * lenScale;
            node->mVelocity = node->mV0;

            node->mDrift     = gZeroVector;
            node->mOrigin    = *pos;
            node->mRenderPos = *pos;
            node->mTypeFlag  = 0;
            node->mSpawnTime = (float)mTheGame->mTimePassed;

            if (!(VisualRand() * (double)kRandPercent >= kProfileSplit)) {
                CopyColorKey(node->mColorKey0, gSparkColorAStart);
                CopyColorKey(node->mColorKey1, gSparkColorAMid);
                CopyColorKey(node->mColorKey2, gSparkColorAEnd);
            } else {
                CopyColorKey(node->mColorKey0, gSparkColorBStart);
                CopyColorKey(node->mColorKey1, gSparkColorBMid);
                CopyColorKey(node->mColorKey2, gSparkColorBEnd);
            }

            ++spawned;
            node->mLife = 1.0f;
        } while (!((double)spawned >= (double)limit2));
    }

    // Игра берётся из блока, а не из глобала
    ThrowLamp::Spawn(mTheGame, pos, (float)((double)countF * (double)kLampGain), kLampLifetime, kLampAtten2);
}

// 0x594070 - снять узел с головы free-списка и переставить в голову активного;
// пул исчерпан -> 0
ParticleNode* TaskParticles::AllocNode() {
    ParticleNode* const node = mFreeList;
    if (!node) {
        return nullptr;
    }
    mFreeList   = node->mNext;
    node->mNext = mActiveList;
    mActiveList = node;
    return node;
}

// 0x594030 - выцепить node из активного списка и вернуть его в free-список.
// prev == 0 - node стоит в голове активного, и голова переезжает на node->mNext
void TaskParticles::FreeNode(ParticleNode* node, ParticleNode* prev) {
    if (!prev) {
        mActiveList = node->mNext;
    } else {
        prev->mNext = node->mNext;
    }
    node->mNext = mFreeList;
    mFreeList   = node;
}

// 0x594090 - всплеск вторичных искр из умирающего носителя; count уже усечён в 0..4
void TaskParticles::SpawnFromNode(const ParticleNode* src, uint32 count) {
    if (!mFreeList) {
        return;
    }
    if (count == 0) {
        return;
    }

    uint32 spawned = 0;
    do {
        ParticleNode* const node = AllocNode();
        if (!node) {
            return;
        }

        const float r0 = (float)(VisualRand() * (double)kKingRandScale);
        const float s1 = (float)(VisualRand() * (double)kKingRandScale - (double)r0);
        const float r1 = (float)(VisualRand() * (double)kKingRandScale);
        const float s2 = (float)(VisualRand() * (double)kKingRandScale - (double)r1);
        const float r2 = (float)(VisualRand() * (double)kKingRandScale);
        const float s3 = (float)(VisualRand() * (double)kKingRandScale - (double)r2);

        // Конус разброса по осям мирового базиса
        node->mV0       = gWorldRight * s1 + gWorldFront * s2 + gWorldUp * s3;
        node->mVelocity = node->mV0;

        node->mDrift     = src->mDrift;
        node->mOrigin    = src->mRenderPos;
        node->mRenderPos = src->mRenderPos;
        node->mTypeFlag  = 1;
        node->mSpawnTime = (float)mTheGame->mTimePassed;

        // Монетка цветового профиля по тем же "процентам"; NaN - профиль A
        if (!(VisualRand() * (double)kRandPercent >= kProfileSplit)) {
            CopyColorKey(node->mColorKey0, gSparkColorAStart);
            CopyColorKey(node->mColorKey1, gSparkColorAMid);
            CopyColorKey(node->mColorKey2, gSparkColorAEnd);
        } else {
            CopyColorKey(node->mColorKey0, gSparkColorBStart);
            CopyColorKey(node->mColorKey1, gSparkColorBMid);
            CopyColorKey(node->mColorKey2, gSparkColorBEnd);
        }

        node->mLife = 1.0f;
    } while (++spawned < count);
}

// 0x5943A0 - баллистика считается по возрасту, а не интегрированием:
// renderPos = origin + (drift + v0)*age + g*age*age/2. Смерть только при age > предела (NaN живёт),
// всплеск только при > 70, кламп ресурса ловит и NaN
void TaskParticles::Process() {
    ParticleNode* prev = nullptr;
    ParticleNode* node = mActiveList;

    while (node) {
        // age округляется до float один раз
        const float age = (float)(mTheGame->mTimePassed - node->mSpawnTime);

        const bool expired = node->mTypeFlag != 0 ? (age > kSparkLifetime)
                                                  : (age > kCarrierLifetime);
        if (expired) {
            ParticleNode* const dead = node;
            node                     = node->mNext;

            // Умерший носитель (mTypeFlag == 0) в 30% случаев рассыпается на 0..4 вторичные искры;
            // у вторичной искры rand не зовётся вовсе
            if (dead->mTypeFlag == 0 && VisualRand() * (double)kRandPercent > kBurstChance) {
                SpawnFromNode(dead, (uint32)(int32)(VisualRand() * (double)kRandBurst));
            }
            FreeNode(dead, prev);
        } else {
            const Vector3 gAge = gParticleGravity * age;
            // Скорость сноса = дрейф носителя + начальная скорость
            node->mRenderPos = node->mOrigin + (node->mDrift + node->mV0) * age + gAge * (age * kHalf);
            node->mVelocity  = node->mV0 + gAge;

            // Фаза жизни для цвета списывается кадровой ставкой mGlobalRate;
            // в поле уходит float, сравнение с нулём - по неокруглённому значению
            const double life = (double)node->mLife - mTheGame->mGlobalRate * (double)kLifeDecay;
            node->mLife       = (float)life;
            if (!(life >= 0.0f)) {
                node->mLife = 0.0f;
            }
        }

        // Хвост общий для обеих веток: на ветке смерти node уже указывает на следующий узел,
        // поэтому prev становится он сам и в этом кадре он не обрабатывается
        prev = node;
        if (!node) {
            break;
        }
        node = node->mNext;
    }

    ThrowLamp::UpdateAll((float)mTheGame->mTimePassed);
    // Перепланирование на следующий кадр
    Task::AddNodeToManager(1);
}
