#pragma once
#include "graphics/rhi/Device.h"
#include "math/Vector3.h"

#include <vector>

// Точка съёмки куба и посредник параллакса вокруг неё (бокс или сфера) в мире;
// начало дальнего слоя, м (0 - дальнего куба нет)
struct EnvProbeCapture {
    bool mValid {};
    Vector3 mPosition {};
    rhi::EnvProxyMode mProxy {rhi::kEnvProxyOff};
    Vector3 mBoxMin {};
    Vector3 mBoxMax {};
    float mRadius {};
    float mFarStart {};
};

// Огонь куба: позиция в мире, радиус светящегося тела (м), его яркость (линейная,
// HDR) и запас, с которым его закрывает поверхность перед ним из точки съёмки (м и
// доля расстояния)
struct EnvProbeLight {
    Vector3 mPosition {};
    float mRadius {};
    float mColor[3] {};
    float mOcclusionBias {};
    float mOcclusionShare {};
};

// Огни снятой грани: не дальше mFarPlane от точки съёмки mOrigin, не больше mMaxLights
// самых ярких (по энергии: яркость на телесный угол тела)
struct EnvFaceLights {
    const EnvProbeLight* mLights {};
    uint32 mCount {};
    uint32 mMaxLights {};
    Vector3 mOrigin {};
    float mFarPlane {};
};

// Куб окружения отложенного освещения: куб граней RGBA16F с полной цепочкой мипов,
// куб чтения RGBA16F (уровни до стороны kMinFilteredSize) и цель грани RGBA8 с
// глубиной D32F. Грань рисуется в цель грани программами прямого пути (цвет в
// гамме) и переносится в грань куба граней в линейном пространстве, в альфу -
// расстояние от точки съёмки до поверхности по глубине грани; когда записаны
// все шесть, строятся мипы куба граней, и из них - уровни куба чтения: уровень 0 -
// копия, следующие - свёртка с лепестком GGX шероховатости уровня (без префильтра -
// копия уровня 0 и мипы куба чтения усреднением 2x2). Куб чтения
// меняется только целиком. Грани - в порядке и ориентации D3D (+X, -X, +Y, -Y,
// +Z, -Z); что в какую грань рисовать, решает вызывающий. Огни граней круга в куб
// не рисуются: самые яркие без повторов уходят вместе с кубом чтения в константы
// прохода отражений и воды, где их отражение считается по позициям (пятно в кубе
// дробилось бы мипами и выборками префильтра).
// Дальний куб - из того же снимка: тексели куба граней ближе начала дальнего слоя
// (EnvProbeCapture::mFarStart) - дыры, они заполняются окружающей далью по мипам
// (куб разделения), заполненный уровень 0 (куб дали с полной цепочкой мипов) проходит
// свой префильтр в куб дали для чтения. Префильтр дальнего куба идёт кадром позже
// смены (FilterPendingFar): пик времени обмена не растёт, а дальнему слою точка
// съёмки почти безразлична. Без префильтра - копия уровня 0 и мипы усреднением в
// том же кадре
class EnvProbe {
public:
    static constexpr uint32 kFaces = 6;
    // Наименьшая сторона уровня куба чтения: на гранях меньше широкий лепесток
    // ложится на тексели граней кубиками
    static constexpr uint32 kMinFilteredSize = 8;
    // Уровней куба чтения при наибольшей стороне 512
    static constexpr uint32 kMaxFilteredLevels = 7;
    static constexpr uint32 kMaxFilterSamples  = 128;

    bool Init(rhi::Device* device);
    void Shutdown();
    bool IsAvailable() const { return mTransferPipeline.IsValid() && mFilterPipeline.IsValid(); }

    // Кубы и цель грани стороны size; при другой стороне создаются заново, куба
    // для чтения нет до следующего Complete. Сторона, которую создать не удалось,
    // повторно не пробуется
    bool Prepare(uint32 size);
    void Release();
    uint32 GetSize() const { return mSize; }
    rhi::RenderTarget GetFaceTarget() const { return mFaceTarget; }
    // Снятую грань - в грань face куба граней, огни lights - в огни круга; вне
    // прохода. depthScale, depthBias - _33, _43 проекции грани. Возврат - огней грани
    uint32 StoreFace(uint32 face, float depthScale, float depthBias, const EnvFaceLights& lights);
    // Все грани куба граней сняты из точки capture: его мипы, уровни куба чтения
    // (samples выборок на тексель, 0 - копия уровня 0 и мипы усреднением), куб
    // чтения получает точку съёмки; при capture.mFarStart > 0 - заполнение дальнего
    // куба, его префильтр - FilterPendingFar следующего кадра
    void Complete(const EnvProbeCapture& capture, uint32 samples);
    // Отложенный префильтр дальнего куба; false - его не было
    bool FilterPendingFar();
    // Куба для чтения больше нет
    void Invalidate() {
        mCapture.mValid    = false;
        mFarCapture.mValid = false;
    }

    bool IsReady() const { return mCapture.mValid && mCube.IsValid(); }
    rhi::Texture GetCube() const { return mCube; }
    // Линейная выборка с мипами
    rhi::Sampler GetSampler() const { return mCubeSampler; }
    // Огни куба чтения (rhi::EnvReflectLightConstants): буфер и его копия
    rhi::Buffer GetReflectLights() const { return mReflectLightConstants; }
    const rhi::EnvReflectLightConstants& GetReflectLightData() const { return mReflectLights; }
    uint32 GetReflectLightCount() const { return static_cast<uint32>(mReflectLights.count[0]); }
    uint32 GetMaxMip() const { return mLevels > 0 ? mLevels - 1 : 0; }
    const EnvProbeCapture& GetCapture() const { return mCapture; }
    // Дальний куб: уровни те же, что у куба чтения; точка съёмки - своего круга
    bool IsFarReady() const { return IsReady() && mFarCapture.mValid && mFarCube.IsValid(); }
    // Куб, снятый целиком в этом же кадре после сброса, в отражения не идёт: фон и
    // мир в первом кадре заезда ещё не готовы
    void MarkFresh(bool fresh) { mFresh = fresh; }
    bool IsReadable() const { return IsReady() && !mFresh; }
    bool IsFarReadable() const { return IsReadable() && IsFarReady(); }
    rhi::Texture GetFarCube() const { return mFarCube; }
    const EnvProbeCapture& GetFarCapture() const { return mFarCapture; }

private:
    // Уровень level грани face в цели targets (уровни mLevels) из куба source с мипами
    void FilterFace(rhi::Texture source, rhi::RenderTarget (&targets)[kMaxFilteredLevels][kFaces], uint32 level, uint32 face, uint32 samples);
    // Полноэкранный треугольник программы pipeline в цель target стороны extent;
    // текстуры слотов 0..3
    void DrawFace(rhi::Pipeline pipeline, rhi::RenderTarget target, uint32 extent, const rhi::Texture (&textures)[4]);
    bool UploadFilterConstants(const rhi::EnvFilterConstants& constants);
    // Кубы дальнего слоя; false - не созданы (повторно не пробуются до смены стороны)
    bool PrepareFar();
    void ReleaseFar();
    // Разделение, мипы, заполнение уровня 0 куба дали
    void BuildFarSource(float farStart);
    // Самые яркие огни грани - в огни круга; возврат - их число
    uint32 GatherLights(const EnvFaceLights& lights);

    // Огни круга - в константы прохода отражений
    void StoreReflectLights();

    // Огонь грани круга: яркость тела, запас закрытия из точки съёмки (м), энергия
    struct PlacedLight {
        Vector3 mPosition;
        float mRadius;
        float mColor[3];
        float mOcclusion;
        float mEnergy;
    };

    rhi::Device* mDevice {};
    rhi::Pipeline mTransferPipeline;
    rhi::Pipeline mFilterPipeline;
    rhi::Pipeline mFarSplitPipeline;
    rhi::Pipeline mFarFillPipeline;
    rhi::Buffer mFilterConstants;
    rhi::Buffer mReflectLightConstants;
    rhi::EnvReflectLightConstants mReflectLights {};
    std::vector<PlacedLight> mFaceLights;
    std::vector<PlacedLight> mCycleLights;
    rhi::Sampler mPointSampler;
    rhi::Sampler mCubeSampler;
    uint32 mSize {};
    uint32 mFailedSize {};
    // Уровней куба граней и куба чтения
    uint32 mCaptureLevels {};
    uint32 mLevels {};
    rhi::Texture mCaptureCube;
    rhi::RenderTarget mCaptureFaces[kFaces];
    rhi::Texture mCube;
    rhi::RenderTarget mCubeTargets[kMaxFilteredLevels][kFaces];
    rhi::Texture mFaceColor;
    rhi::Texture mFaceDepth;
    rhi::RenderTarget mFaceTarget;
    EnvProbeCapture mCapture;
    // Дальний слой: разделение и заполненная даль (полные цепочки мипов), куб чтения
    rhi::Texture mFarMask;
    rhi::RenderTarget mFarMaskFaces[kFaces];
    rhi::Texture mFarSource;
    rhi::RenderTarget mFarSourceFaces[kFaces];
    rhi::Texture mFarCube;
    rhi::RenderTarget mFarTargets[kMaxFilteredLevels][kFaces];
    bool mFarFailed {};
    // Заполненная даль ждёт префильтра: выборок, точка съёмки
    bool mFarPending {};
    bool mFresh {};
    uint32 mFarPendingSamples {};
    EnvProbeCapture mFarPendingCapture;
    EnvProbeCapture mFarCapture;
};

extern EnvProbe gEnvProbe;
