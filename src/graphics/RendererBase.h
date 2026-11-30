#pragma once
#include "core/common.h"
#include "graphics/LightData.h"
#include "math/Matrix.h"
#include "math/Plane.h"
#include "math/Vector3.h"

class GfxSurface;
class GameModule;
class Material;
class Texture;
class Mask;
struct MeshVertex;

// 0x651718 - абстрактная база рендерера (vtable); отдельно не создаётся, только как база
// Renderer. Порядок виртуальных методов совпадает с таблицей. Данные объявлены здесь,
// невиртуальные методы - в Renderer.
class RendererBase {
public:
    // Плоскости фрустума: биты mClipPlaneMask и коды ClipPolyByFrustumPlane
    enum : int32 {
        kClipNear        = 0x1,
        kClipLeft        = 0x2,
        kClipTop         = 0x4,
        kClipBottom      = 0x8,
        kClipRight       = 0x10,
        kClipFar         = 0x20, // полигонами не клипается
        kClipFrustumMask = kClipNear | kClipLeft | kClipTop | kClipBottom | kClipRight,
        kClipInside      = 0x40, // IsPointVisible: сфера целиком внутри
    };

    // [0] 0x5DD230 - пусто; GameRenderer кладёт событие в очередь TheGame
    virtual int NotifyEvent(intptr_t event);
    // [1] 0x5ED950 - рендер ovl-кластера комнаты
    virtual void RenderOvlNode(void* ovlNode);
    // [2] 0x5ED940 - GameModule::SetupRenderer
    virtual void SetupFromGameModule(GameModule* module);

    // 0x5AEE60 - Sutherland-Hodgman клип полигона одной плоскостью frustum (код plane: 1 near,
    // 2 лево, 4 верх, 8 низ, 16 право); индексы in -> out, возврат - число выходных вершин
    int ClipPolyByFrustumPlane(int count, int32* out, int32* in, int planeCode);
    // 0x5AED30 - интерполяция новой вершины в mClipVertices[mClipVertexCount] по
    // параметру t между a и b
    void EmitClippedVertex(int32* outIdx, int a, int b, double t);
    // 0x5AEB50 - пересечение ребра с плоскостью frustum: t из кода плоскости (без клампа), затем
    // EmitClippedVertex
    int EmitClippedVertexFrustum(int32* outIdx, int curIdx, int prevIdx, int planeCode);

    // 0x5ACCD0 - инициализация всего состояния (identity-стеки, умолчания near/far/ambient/fog,
    // вьюпорт из размеров поверхности)
    RendererBase(GfxSurface* surface);

    // Состояние 3D-рендера. Создаётся в конструкторе SceneElement и пересоздаётся целиком при
    // смене разрешения или окна; переносится только mFrameMarker.
    // Система координат: матрицы row-vector (v' = v * M), ось глубины - Y (деление на y даёт NDC),
    // FOV фиксирован 90 градусов; плоскости frustum строятся из строк view-матрицы (cos45).
    // 0x14 - экранные точки DrawLine3D (по одной на вершину клипнутого отрезка); запись 0x2C
    // байт, остаток записи не размечен
    struct ScreenPoint {
        int32 mX;
        int32 mY;
        uint8 gap8[0x2C - 0x8];
    };
    ScreenPoint mScreenPoints[22]; // 0x14

    // --- Workspace софт-клиппера полигонов (Sutherland-Hodgman) ---
    // Пул вершин в camera-space (вход + вершины, порождённые отсечением). Заполняют
    // PushPortalWindow (4 угла портала) и DrawLine3D
    Vector3 mClipVertices[22]; // 0x4C8
    // Ping-pong списки индексов вершин полигона (выбор id & 1)
    int32 mClipIndices[2][22] {}; // 0x6DC
    // Курсор записи в пул вершин (индекс следующей свободной)
    int32 mClipVertexCount {}; // 0x78C

    // --- Ресурсы текущего модуля (заполняет SetupFromGameModule) ---
    int32 mTextureFilesCount {}; // 0x790
    int32 mMaterialsCount {};    // 0x794
    int32 mMasksCount {};        // 0x798
    GfxSurface* mSurface;        // 0x79C (аргумент ctor)

    // --- Вьюпорт софт-растеризатора, fixed-point 12.20 ---
    // X/Y = 0, HalfW/HalfH = ((w-1)/2) << 20. Проекция: x = X + HalfW * (1 + x/y),
    // y = Y + HalfH * (1 - z/y). Пиксельная ширина = (HalfW >> 19) + 1
    int32 mViewportX {};  // 0x7A0
    int32 mViewportY {};  // 0x7A4
    int32 mViewportHalfW; // 0x7A8
    int32 mViewportHalfH; // 0x7AC
    // Ёмкость матричных стеков и стека вьюпортов
    static constexpr int32 kMatrixStackSize = 20;
    // Предел вершин матричных стеков: на нём push мировой матрицы не делается, а портал
    // не открывается - так обрывается рекурсия зеркал, смотрящих друг в друга
    static constexpr int32 kMatrixStackLimit = 18;

    // Стек сохранённых вьюпортов (портальная рекурсия), глубина mViewportStackDepth равна
    // mProjMatrixTop. Push: SetCameraTransform / PushPortalWindow; pop: PopPortalWindow
    int32 mViewportStackX[kMatrixStackSize] {};     // 0x7B0
    int32 mViewportStackY[kMatrixStackSize] {};     // 0x800
    int32 mViewportStackHalfW[kMatrixStackSize] {}; // 0x850
    int32 mViewportStackHalfH[kMatrixStackSize] {}; // 0x8A0

    // --- Матричные стеки (все identity в ctor, вершины - ниже) ---
    // Накопленные полные матрицы local -> world * view * proj (деление на y даёт NDC)
    Matrix mFullMatrixStack[kMatrixStackSize]; // 0x8C0, вершина mFullMatrixTop
    // Аффинные инверсии mFullMatrixStack; [top].pos = позиция камеры
    // в текущем локальном пространстве (GetCameraPos, IsCameraFrontOfPlane)
    Matrix mFullMatrixInvStack[kMatrixStackSize]; // 0xC80
    // Хвостовой guard-слот области mFullMatrixInvStack (только ctor)
    Matrix mFullMatrixInvGuard; // 0x1040
    // Текущая view-матрица world -> camera (пишет SetCameraTransform)
    Matrix mViewMatrix; // 0x1070
    // [0] - обратная view (camera -> world, pos - камера в мире); [1..19] - стек проекционных
    // матриц, вершина mProjMatrixTop; порталы пушат обрезанную проекцию
    Matrix mProjMatrixStack[kMatrixStackSize]; // 0x10A0
    // Стек мировых матриц local -> world, вершина mWorldMatrixTop
    Matrix mWorldMatrixStack[kMatrixStackSize]; // 0x1460
    // Guard-слот области mWorldMatrixStack (только ctor)
    Matrix mWorldMatrixGuard; // 0x1820

    // --- Вершины стеков (все 0 в ctor; SetCameraTransform ставит матричные в 1) ---
    int32 mFullMatrixTop {};      // 0x2020 (общая для Full и FullInv)
    int32 mProjMatrixTop {};      // 0x2024
    int32 mViewportStackDepth {}; // 0x2028
    int32 mWorldMatrixTop {};     // 0x202C
    Material* mMaterials {};      // 0x2044 (стек материалов модуля)
    Texture** mTextureFiles {};   // 0x2048
    Mask** mMasks {};             // 0x204C
    // Маска плоскостей kClip*, пересекаемых текущей сферой (IsPointVisible).
    // Конвейер растеризации клипает только по установленным битам
    int32 mClipPlaneMask {}; // 0x2050

    // Минимум проходов цепочки материалов (BlockAnmObj::mRenderPass): пропускаются первые N
    // материалов цепочки
    int32 mMaterialPassSkip {}; // 0x2054
    // --- Статистика кадра ---
    int32 mStatSwFaces {}; // 0x2058 (треугольники SW/per-face пути)
    // Строка "old" профайлера; только зануляется, всегда 0
    int32 mStatSwFacesByKind[8] {}; // 0x205C
    // HW-треугольники по категориям: индекс = (mat.mFlags & MATERIAL_HAS_TEXTURE) +
    // {0: flag 2, 2: flag 1, 4: flag 3 processed, 6: flag 3}
    int32 mStatHwFaces[8] {}; // 0x207C
    int32 mStatHwMeshes {};   // 0x209C (число HW draw-вызовов)
    // [0] - треугольники STRIP-граней одного per-face HW-пути, [1] - другого, [8] - число STRIP
    // draw-вызовов (общий для обоих); остальное только зануляется
    int32 mStatStripFaces[19] {}; // 0x20A0
    // Статистика кадра от mStatSwFaces до конца mStatStripFaces обнуляется одним блоком
    static constexpr size_t kFrameStatsSize = (1 + 8 + 8 + 1 + 19) * sizeof(int32);
    // Статистика коллизий кадра: снимок счётчика в EndRenderPass, печать в
    // DrawProfilerStats
    int32 mColFacesTested {}; // 0x20EC

    // Глобальная fade-альфа 0..255. BlockLodFade::Render ставит на время отрисовки уровня;
    // подготовка материала умножает на альфу материала и при != 0xFF включает смешивание
    uint8 mFadeAlpha {0xFF}; // 0x20F8
    // Версия world-transform - снимок gTransformGeneration (инкремент на каждый
    // Set/Setup/ResetWorldTransform)
    int32 mTransformStamp; // 0x20FC
    // Маркер кадра (id рендер-прохода) из счётчика TheGame; BlockRoomDesc::PreRender сравнивает с
    // room->mPortalFrameMarker (защита портальной рекурсии). Единственное поле, переносимое при
    // пересоздании объекта
    int32 mFrameMarker {}; // 0x2104
    // Детализация 0..100 (= 100 - ini.mDetailLevel). LodFade: масштаб метрики (100 - x);
    // RenderFace_: порог детального пути
    int32 mDetailPercent {}; // 0x2108
    // Индекс глаза для стерео-рендера (0/1, меняет знак сдвига/наклона)
    int32 mStereoEye {};         // 0x210C
    double mNearPlane {1.0};     // 0x2110 (и масштаб мира софт-пути)
    double mFarPlane {100000.0}; // 0x2118
    // Глобальный темп игры (GameBase::mGlobalRate, пишется каждый кадр)
    double mGlobalRate {0.1}; // 0x2120
    // Время кадра (пишется каждый кадр из RenderRoom)
    double mTimePassed {};     // 0x2128
    double mStereoEyeShift {}; // 0x2130
    double mStereoTilt {};     // 0x2138
    // Текущий ambient (R-компонента) - кэш SetAmbient для восстановления
    double mAmbientR {0.3}; // 0x2140
    // Масштаб экрана/mip (= ini.mScreenScale)
    double mScreenScale {1.0}; // 0x2148
    // double = mDetailPercent * 0.01 с клампом [0,1] (пишет SetCameraTransform)
    double mDetailFactor {}; // 0x2150
    // Туман: нормированные на mNearPlane границы (кэш SetFog для
    // восстановления)
    float mFogEndNorm {1000.0f};   // 0x2158
    float mFogStartNorm {1000.0f}; // 0x215C
    // Индекс цвета тумана в палитре GfxSurface (+8), -1 = выключен
    int32 mFogColorIndex {-1}; // 0x2160
    // Вьюпорт в пикселях (из fixed-point полей >> 20)
    int32 mViewportOutX {};            // 0x2164
    int32 mViewportOutY {};            // 0x2168
    int32 mViewportOutHalfW {};        // 0x216C
    int32 mViewportOutHalfH {};        // 0x2170
    GameModule* mCurrentGameModule {}; // 0x21B0

    // Назначение прохода. Логика игры, которую исполняет обход сцены (видимость
    // машин, пробы фар, порядок детей, свет, двойники свечений, люди), идёт
    // только в главном виде и в зеркалах; проходы без побочных эффектов (тени,
    // грани кубов окружения) её не трогают
    enum class PassKind : uint8 {
        Main,
        Mirror,
        Shadow,
        EnvFace,
    };
    PassKind GetPassKind() const { return mPassKind; }
    void SetPassKind(PassKind kind) { mPassKind = kind; }
    bool IsSideEffectFree() const { return mPassKind == PassKind::Shadow || mPassKind == PassKind::EnvFace; }

    // Глаз LOD в мире: от него, а не от камеры прохода считаются уровни LOD и
    // дистанции деревьев. Без глаза - камера. projScale - наибольший масштаб
    // проекции вида глаза (экранный размер LOD), 0 - своей проекции
    void SetLodEye(const Vector3* eye, float projScale = 0.0f) {
        mLodEyeSet = eye != nullptr;
        if (eye) {
            mLodEye = *eye;
        }
        mLodProjScale = projScale;
    }
    bool HasLodEye() const { return mLodEyeSet; }
    const Vector3& GetLodEye() const { return mLodEye; }
    float GetLodProjScale() const { return mLodProjScale; }

    // Терраин в обходе не рисуется (каскады теней без тени терраина). Его сетка построена
    // под главную камеру: вне её вида она грубая и тень даёт неточную
    void SetTerrainSkipped(bool skipped) { mTerrainSkipped = skipped; }
    bool IsTerrainSkipped() const { return mTerrainSkipped; }

private:
    PassKind mPassKind {PassKind::Main};
    bool mTerrainSkipped {};
    Vector3 mLodEye;
    float mLodProjScale {};
    bool mLodEyeSet {};
};
