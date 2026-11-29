#include "core/UserSettings.h"
#include "debug/DebugPanel.h"
#include "debug/DebugUi.h"
#include "debug/LightCapture.h"
#include "game/world/OffscreenLamps.h"
#include "game/world/PaintedLamps.h"
#include "graphics/LightData.h"
#include "graphics/Renderer.h"
#include "graphics/frame/DeferredRenderer.h"
#include "graphics/frame/FrameRenderer.h"
#include "graphics/frame/TunnelLampSettings.h"
#include "math/Matrix.h"
#include "third_party/imgui/imgui.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {

constexpr uint32 kColorLight      = 0xFF40E0FF;
constexpr uint32 kColorInnerCone  = 0xFF2080A0;
constexpr uint32 kColorSubtree    = 0xFFFFE040;
constexpr uint32 kColorLabel      = 0xFFFFFFFF;
constexpr uint32 kColorLabelOther = 0xFFB0FFB0;
constexpr float kPi               = 3.14159265f;

enum Column : uint32 {
    kColumnName,
    kColumnType,
    kColumnOrigin,
    kColumnDistance,
    kColumnRange,
    kColumnColor,
    kColumnSet,
    kColumnState,
    kColumnCount,
};

struct Camera {
    bool mValid {};
    Vector3 mEye {};
    Vector3 mForward {};
    // Плоскости пирамиды вида в мире: внутри - n * p + offset <= 0
    Vector3 mNormal[5] {};
    float mOffset[5] {};
};

struct Row {
    const LightRecord* mRecord {};
    float mDistance {};
    float mRange {};
    bool mOnScreen {};
};

std::vector<LightRecord> sFrame;
std::vector<Row> sRows;
bool sPaused        = false;
bool sOnScreenOnly  = false;
bool sAllViews      = false;
bool sLabelOnScreen = false;
char sFilter[64] {};
const void* sSelectedKey   = nullptr;
uint32 sSelectedOccurrence = 0;
ImGuiTableColumnSortSpecs sSort {};

Camera BuildCamera() {
    Camera camera;
    Matrix viewProj;
    if (!DebugGetCamera(viewProj)) {
        return camera;
    }
    const Vector3 origin = viewProj.TransformPoint({});
    const Vector3 axis[3] {viewProj.TransformPoint({1.0f, 0.0f, 0.0f}) - origin, viewProj.TransformPoint({0.0f, 1.0f, 0.0f}) - origin, viewProj.TransformPoint({0.0f, 0.0f, 1.0f}) - origin};
    // Коэффициенты по компонентам вида x, y, z и сдвиг
    const float planes[5][4] = {
        {1.0f, -1.0f, 0.0f, 0.0f},
        {-1.0f, -1.0f, 0.0f, 0.0f},
        {0.0f, -1.0f, 1.0f, 0.0f},
        {0.0f, -1.0f, -1.0f, 0.0f},
        {0.0f, -1.0f, 0.0f, 0.01f},
    };
    for (uint32 i = 0; i < 5; ++i) {
        const float* a = planes[i];
        Vector3 n {a[0] * axis[0].x + a[1] * axis[0].y + a[2] * axis[0].z, a[0] * axis[1].x + a[1] * axis[1].y + a[2] * axis[1].z, a[0] * axis[2].x + a[1] * axis[2].y + a[2] * axis[2].z};
        float offset       = a[0] * origin.x + a[1] * origin.y + a[2] * origin.z + a[3];
        const float length = static_cast<float>(n.Length());
        if (length <= 0.0f) {
            return camera;
        }
        camera.mNormal[i] = n / length;
        camera.mOffset[i] = offset / length;
    }
    const Matrix inverse = viewProj.GetInverse();
    camera.mEye          = inverse.TransformPoint({});
    camera.mForward      = inverse.TransformDir({0.0f, 1.0f, 0.0f}).Normalized();
    camera.mValid        = true;
    return camera;
}

bool SphereOnScreen(const Camera& camera, const Vector3& center, float radius) {
    for (uint32 i = 0; i < 5; ++i) {
        if (camera.mNormal[i].Dot(center) + camera.mOffset[i] > radius) {
            return false;
        }
    }
    return true;
}

bool IsDeferredMain(const LightRecord& record) {
    return record.mOutcome.mFate == LightFate::Deferred || record.mOutcome.mFate == LightFate::DeferredDropped;
}

float RangeOf(const LightRecord& record) {
    if (record.mType == LightData::kTypeDirectional) {
        return 0.0f;
    }
    if (record.mOutcome.mRange > 0.0f) {
        return IsDeferredMain(record) ? record.mOutcome.mLimitedRange : record.mOutcome.mRange;
    }
    return record.mAttenuation[2] > 0.0f ? 4.0f / std::sqrt(record.mAttenuation[2]) : 0.0f;
}

// Половина внешнего угла конуса: углы данных - полные
float HalfOuter(const LightRecord& record) {
    return std::clamp(record.mOuterCone * 0.5f, 0.0f, kPi * 0.5f);
}

bool LightOnScreen(const Camera& camera, const LightRecord& record, float range) {
    if (record.mType == LightData::kTypeDirectional) {
        return true;
    }
    if (record.mType == LightData::kTypeSpot) {
        const float cosine = std::cos(HalfOuter(record));
        if (cosine >= 0.5f) {
            // Сфера через вершину и край основания сектора
            const float t = range / (2.0f * cosine);
            return SphereOnScreen(camera, record.mPosition + record.mDirection.Normalized() * t, t);
        }
    }
    return SphereOnScreen(camera, record.mPosition, range);
}

bool IsGlobal(const LightRecord& record) {
    return !record.mOutcome.mSubtree || (record.mOutcome.mFate == LightFate::Deferred && record.mOutcome.mDeferredId < 0);
}

bool IsDropped(const LightRecord& record) {
    return record.mOutcome.mFate == LightFate::DeferredDropped || record.mOutcome.mFate == LightFate::ManagerDropped;
}

const char* TypeName(int32 type) {
    switch (type) {
        case LightData::kTypeDirectional:
            return "направленный";
        case LightData::kTypePoint:
            return "точечный";
        case LightData::kTypeSpot:
            return "прожектор";
        default:
            return "нет";
    }
}

const char* OriginName(LightOrigin origin) {
    switch (origin) {
        case LightOrigin::Sun:
            return "погода: солнце";
        case LightOrigin::Moon:
            return "погода: луна";
        case LightOrigin::Sky:
            return "погода: небо";
        case LightOrigin::Headlight:
            return "фары модели";
        case LightOrigin::VehicleBeam:
            return "фара";
        case LightOrigin::VehicleStop:
            return "стоп";
        case LightOrigin::VehicleReverse:
            return "задний ход";
        case LightOrigin::IllumLevel:
            return "ILLUM_LEVEL";
        case LightOrigin::Effect:
            return "эффект";
        default:
            return "лампа модуля";
    }
}

const char* FlickerName(int32 mode) {
    switch (mode) {
        case LightData::kFlickerOff:
            return "выключен";
        case LightData::kFlickerOn:
            return "включён";
        case LightData::kFlickerDelayedOn:
            return "включится со следующего кадра";
        case LightData::kFlickerFadeOut:
            return "гаснет";
        case LightData::kFlickerFadeIn:
            return "разгорается";
        case LightData::kFlickerInitial:
            return "начальный";
        default:
            return "?";
    }
}

void FormatView(const LightRecord& record, char* out, size_t size) {
    if (record.mOutcome.mMainView) {
        std::snprintf(out, size, "главный");
        return;
    }
    const char* view = "главный, другой проход";
    switch (static_cast<FrameView>(record.mView)) {
        case FrameView::MirrorSide:
            view = "боковое зеркало";
            break;
        case FrameView::Cab:
            view = "кабина";
            break;
        case FrameView::MirrorTop:
            view = "верхнее зеркало";
            break;
        default:
            break;
    }
    const char* pass = "";
    switch (static_cast<Renderer::PassKind>(record.mPass)) {
        case Renderer::PassKind::Mirror:
            pass = ", проход зеркала";
            break;
        case Renderer::PassKind::Shadow:
            pass = ", проход теней";
            break;
        case Renderer::PassKind::EnvFace:
            pass = ", грань окружения";
            break;
        default:
            break;
    }
    std::snprintf(out, size, "%s%s", view, pass);
}

void FormatState(const LightRecord& record, char* out, size_t size) {
    switch (record.mOutcome.mFate) {
        case LightFate::Deferred:
            if (record.mOutcome.mDeferredId >= 0) {
                std::snprintf(out, size, "deferred, поддерево");
            } else if (record.mOutcome.mOffscreen) {
                std::snprintf(out, size, "deferred, всем, вне обхода");
            } else {
                std::snprintf(out, size, "deferred, всем");
            }
            return;
        case LightFate::DeferredDropped:
            std::snprintf(out, size, "отброшен: список deferred полон");
            return;
        case LightFate::DeferredReplaced:
            std::snprintf(out, size, "заменён лучами фар");
            return;
        case LightFate::ManagerDropped:
            std::snprintf(out, size, "отброшен: менеджер света полон");
            return;
        case LightFate::Forward:
            if (record.mForwardSlot >= 0) {
                std::snprintf(out, size, "forward, слот %d", record.mForwardSlot);
            } else {
                std::snprintf(out, size, "forward, не в шейдере");
            }
            return;
    }
}

bool ContainsNoCase(const char* text, const char* pattern) {
    if (!pattern[0]) {
        return true;
    }
    for (; *text; ++text) {
        const char* a = text;
        const char* b = pattern;
        while (*a && *b && std::tolower(static_cast<uint8>(*a)) == std::tolower(static_cast<uint8>(*b))) {
            ++a;
            ++b;
        }
        if (!*b) {
            return true;
        }
    }
    return false;
}

bool MatchesFilter(const LightRecord& record) {
    return ContainsNoCase(record.mName, sFilter) || ContainsNoCase(record.mPath, sFilter) || ContainsNoCase(record.mOwner, sFilter);
}

bool IsSelected(const LightRecord& record) {
    return sSelectedKey && record.mKey == sSelectedKey && record.mOccurrence == sSelectedOccurrence;
}

void SortRows() {
    const bool ascending = sSort.SortDirection != ImGuiSortDirection_Descending;
    const auto key       = [](const Row& row) -> float {
        switch (sSort.ColumnIndex) {
            case kColumnType:
                return static_cast<float>(row.mRecord->mType);
            case kColumnOrigin:
                return static_cast<float>(row.mRecord->mOrigin);
            case kColumnRange:
                return row.mRange;
            case kColumnSet:
                return static_cast<float>(row.mRecord->mLightSet);
            default:
                return row.mDistance;
        }
    };
    std::stable_sort(sRows.begin(), sRows.end(), [&](const Row& a, const Row& b) {
        if (sSort.ColumnIndex == kColumnName) {
            const int32 order = strcmp(a.mRecord->mName, b.mRecord->mName);
            return ascending ? order < 0 : order > 0;
        }
        const float ka = key(a);
        const float kb = key(b);
        if (ka != kb) {
            return ascending ? ka < kb : ka > kb;
        }
        return strcmp(a.mRecord->mName, b.mRecord->mName) < 0;
    });
}

void Basis(const Vector3& n, Vector3& u, Vector3& v) {
    const Vector3 helper = std::fabs(n.z) < 0.9f ? Vector3 {0.0f, 0.0f, 1.0f} : Vector3 {1.0f, 0.0f, 0.0f};
    u                    = n.Cross(helper).Normalized();
    v                    = n.Cross(u);
}

void DrawCone(const Vector3& apex, const Vector3& direction, float halfAngle, float range, uint32 color, int32 spokes) {
    Vector3 u;
    Vector3 v;
    Basis(direction, u, v);
    const float angle  = std::min(halfAngle, kPi * 0.5f - 0.01f);
    const Vector3 base = apex + direction * (range * std::cos(angle));
    const float radius = range * std::sin(angle);
    DebugDrawCircle(base, u, v, radius, color);
    for (int32 i = 0; i < spokes; ++i) {
        const float a = 2.0f * kPi * static_cast<float>(i) / static_cast<float>(spokes);
        DebugDrawLine(apex, base + u * (radius * std::cos(a)) + v * (radius * std::sin(a)), color);
    }
}

void DrawSelected(const Camera& camera, const Row& row) {
    const LightRecord& record = *row.mRecord;
    char label[160];
    std::snprintf(label, sizeof(label), "%s\n%s, %s", record.mName, TypeName(record.mType), OriginName(record.mOrigin));
    if (record.mType == LightData::kTypeDirectional) {
        if (!camera.mValid) {
            return;
        }
        const Vector3 from = camera.mEye + camera.mForward * 15.0f;
        const Vector3 dir  = record.mDirection.Normalized();
        const Vector3 to   = from + dir * 5.0f;
        Vector3 u;
        Vector3 v;
        Basis(dir, u, v);
        DebugDrawLine(from, to, kColorLight);
        DebugDrawLine(to, to - dir * 1.0f + u * 0.5f, kColorLight);
        DebugDrawLine(to, to - dir * 1.0f - u * 0.5f, kColorLight);
        DebugDrawText(from, kColorLabel, label);
        return;
    }
    if (record.mType == LightData::kTypeSpot) {
        const Vector3 dir = record.mDirection.Normalized();
        DrawCone(record.mPosition, dir, HalfOuter(record), row.mRange, kColorLight, 8);
        DrawCone(record.mPosition, dir, std::clamp(record.mInnerCone * 0.5f, 0.0f, kPi * 0.5f), row.mRange, kColorInnerCone, 4);
        DebugDrawLine(record.mPosition, record.mPosition + dir * row.mRange, kColorLight);
    } else {
        DebugDrawSphere(record.mPosition, row.mRange, kColorLight);
    }
    if (record.mOutcome.mSubtree && record.mOutcome.mSubtreeRadius > 0.0f) {
        DebugDrawSphere(record.mOutcome.mSubtreeCenter, record.mOutcome.mSubtreeRadius, kColorSubtree);
    }
    DebugDrawText(record.mPosition, kColorLabel, label);
}

void DrawDetails(const Row& row) {
    const LightRecord& r  = *row.mRecord;
    const LightOutcome& o = r.mOutcome;
    char text[96];
    ImGui::Text("Блок: %s", r.mName);
    ImGui::Text("Путь: %s", r.mPath[0] ? r.mPath : "-");
    ImGui::Text("Модуль: %s", r.mModule[0] ? r.mModule : "-");
    ImGui::Text("Происхождение: %s%s%s", OriginName(r.mOrigin), r.mOwner[0] ? ", " : "", r.mOwner);
    FormatView(r, text, sizeof(text));
    ImGui::Text("Вид: %s", text);
    FormatState(r, text, sizeof(text));
    ImGui::Text("Состояние: %s", text);
    if (o.mOffscreen) {
        ImGui::TextDisabled("Обход главного вида до блока лампы не дошёл: подана из списка неподвижных ламп комнат");
    }
    if (o.mFate != LightFate::Forward && r.mForwardSlot >= 0) {
        ImGui::Text("Слот менеджера света (forward): %d", r.mForwardSlot);
    }
    ImGui::Text("Тип: %s   приоритет %d   скрыт %s   излучает %s", TypeName(r.mType), r.mPriority, r.mHidden ? "да" : "нет", r.mEmits ? "да" : "нет");
    ImGui::Text("Цвет: %.3f %.3f %.3f   интенсивность %.3f   уровень fade %.2f (%s)", r.mColor[0], r.mColor[1], r.mColor[2], r.mIntensity, r.mFadeLevel, FlickerName(r.mFlickerMode));
    ImGui::Text("Позиция: %.2f %.2f %.2f", r.mPosition.x, r.mPosition.y, r.mPosition.z);
    ImGui::Text("Направление: %.3f %.3f %.3f", r.mDirection.x, r.mDirection.y, r.mDirection.z);
    ImGui::Text("Затухание a0 %.4g  a1 %.4g  a2 %.4g", r.mAttenuation[0], r.mAttenuation[1], r.mAttenuation[2]);
    if (r.mType == LightData::kTypeSpot) {
        ImGui::Text("Конус: внутренний %.1f°, внешний %.1f° (полные углы)", r.mInnerCone * 180.0f / kPi, r.mOuterCone * 180.0f / kPi);
    }
    if (r.mType != LightData::kTypeDirectional) {
        if (o.mRange > 0.0f) {
            ImGui::Text("Дальность: исходная %.2f, по поддереву %.2f%s", o.mRange, o.mLimitedRange, o.mLimited ? " (урезана)" : "");
        } else {
            ImGui::Text("Дальность: %.2f", row.mRange);
        }
        if (o.mLimited && !IsDeferredMain(r)) {
            ImGui::TextDisabled("Урезание дальности действует только в deferred главного вида");
        }
    }
    if (o.mSubtree) {
        ImGui::Text("Поддерево блока %s: центр %.2f %.2f %.2f, радиус %.2f", r.mName, o.mSubtreeCenter.x, o.mSubtreeCenter.y, o.mSubtreeCenter.z, o.mSubtreeRadius);
    } else {
        ImGui::Text("Поддерево: нет (свет до конца прохода)");
    }
    if (r.mLightSet >= 0) {
        ImGui::Text("Набор ламп поддерева: %d", r.mLightSet);
    }
    if (r.mType != LightData::kTypeDirectional) {
        ImGui::Text("Расстояние до камеры: %.1f   на экране: %s", row.mDistance, row.mOnScreen ? "да" : "нет");
    }
}

void DrawTable(const Camera& camera) {
    const ImGuiTableFlags flags = ImGuiTableFlags_Sortable | ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersOuter |
                                  ImGuiTableFlags_BordersV | ImGuiTableFlags_SizingFixedFit;
    const float detailsHeight = ImGui::GetTextLineHeightWithSpacing() * 17.0f;
    if (!ImGui::BeginTable("##lights", kColumnCount, flags, ImVec2(0.0f, std::max(ImGui::GetContentRegionAvail().y - detailsHeight, 120.0f)))) {
        return;
    }
    const float em = ImGui::GetFontSize();
    ImGui::TableSetupScrollFreeze(1, 1);
    ImGui::TableSetupColumn("Имя", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Тип", ImGuiTableColumnFlags_WidthFixed, em * 6.0f);
    ImGui::TableSetupColumn("Происхождение", ImGuiTableColumnFlags_WidthFixed, em * 8.0f);
    ImGui::TableSetupColumn("Расст.", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_DefaultSort, em * 3.5f);
    ImGui::TableSetupColumn("Дальн.", ImGuiTableColumnFlags_WidthFixed, em * 3.5f);
    ImGui::TableSetupColumn("Цвет", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort, em * 2.0f);
    ImGui::TableSetupColumn("Набор", ImGuiTableColumnFlags_WidthFixed, em * 2.5f);
    ImGui::TableSetupColumn("Состояние", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort, em * 10.0f);
    ImGui::TableHeadersRow();
    if (ImGuiTableSortSpecs* specs = ImGui::TableGetSortSpecs()) {
        if (specs->SpecsCount > 0) {
            sSort = specs->Specs[0];
        }
        specs->SpecsDirty = false;
    }
    SortRows();

    char text[96];
    for (size_t i = 0; i < sRows.size(); ++i) {
        const Row& row            = sRows[i];
        const LightRecord& record = *row.mRecord;
        ImGui::PushID(static_cast<int32>(i));
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(kColumnName);
        if (ImGui::Selectable(record.mName, IsSelected(record), ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowOverlap)) {
            sSelectedKey        = IsSelected(record) ? nullptr : record.mKey;
            sSelectedOccurrence = record.mOccurrence;
        }
        if (record.mPath[0]) {
            ImGui::SetItemTooltip("%s", record.mPath);
        }
        ImGui::TableSetColumnIndex(kColumnType);
        ImGui::TextUnformatted(TypeName(record.mType));
        ImGui::TableSetColumnIndex(kColumnOrigin);
        ImGui::TextUnformatted(OriginName(record.mOrigin));
        if (record.mOwner[0]) {
            ImGui::SetItemTooltip("%s", record.mOwner);
        }
        ImGui::TableSetColumnIndex(kColumnDistance);
        if (record.mType == LightData::kTypeDirectional || !camera.mValid) {
            ImGui::TextUnformatted("-");
        } else {
            ImGui::Text("%.0f", row.mDistance);
        }
        ImGui::TableSetColumnIndex(kColumnRange);
        if (record.mType == LightData::kTypeDirectional) {
            ImGui::TextUnformatted("-");
        } else {
            ImGui::Text("%.0f%s", row.mRange, IsDeferredMain(record) && record.mOutcome.mLimited ? "*" : "");
        }
        ImGui::TableSetColumnIndex(kColumnColor);
        const float scale = record.mIntensity * record.mFadeLevel;
        ImGui::ColorButton("##color", ImVec4(record.mColor[0] * scale, record.mColor[1] * scale, record.mColor[2] * scale, 1.0f), ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoPicker, ImVec2(em * 1.5f, ImGui::GetTextLineHeight()));
        ImGui::TableSetColumnIndex(kColumnSet);
        if (record.mLightSet >= 0) {
            ImGui::Text("%d", record.mLightSet);
        } else {
            ImGui::TextUnformatted("-");
        }
        ImGui::TableSetColumnIndex(kColumnState);
        FormatState(record, text, sizeof(text));
        if (IsDropped(record)) {
            ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.35f, 1.0f), "%s", text);
        } else {
            ImGui::TextUnformatted(text);
        }
        ImGui::PopID();
    }
    ImGui::EndTable();
}

} // namespace

void DrawLightSection() {
    gLightCapture.Request();
    if (!sPaused) {
        sFrame = gLightCapture.GetFrame();
    }
    const Camera camera = BuildCamera();

    ImGui::Text("Режим: %s", gFrameRenderer.IsDeferredLighting() ? "deferred" : "forward");
    ImGui::SameLine();
    ImGui::Checkbox("Пауза", &sPaused);
    ImGui::SetItemTooltip("Держать список кадра, в котором поставлена пауза");
    ImGui::SameLine();
    ImGui::Checkbox("Только на экране", &sOnScreenOnly);
    ImGui::SetItemTooltip("Сфера или конус действия пересекает пирамиду вида главной камеры");
    ImGui::SameLine();
    ImGui::Checkbox("Все виды", &sAllViews);
    ImGui::SetItemTooltip("Также зеркала, кабина и прочие проходы; иначе только главный вид");
    ImGui::SameLine();
    ImGui::Checkbox("Метки на экране", &sLabelOnScreen);
    ImGui::SetItemTooltip("Подписи над всеми лампами списка, видимыми на экране");
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.0f);
    ImGui::InputTextWithHint("##filter", "Фильтр по имени, пути, хозяину", sFilter, sizeof(sFilter));

    sRows.clear();
    uint32 total      = 0;
    uint32 onScreen   = 0;
    uint32 global     = 0;
    uint32 subtree    = 0;
    uint32 limited    = 0;
    uint32 dropped    = 0;
    uint32 forwardLit = 0;
    uint32 offscreen  = 0;
    for (const LightRecord& record : sFrame) {
        if (!sAllViews && !record.mOutcome.mMainView) {
            continue;
        }
        Row row;
        row.mRecord   = &record;
        row.mRange    = RangeOf(record);
        row.mOnScreen = camera.mValid && LightOnScreen(camera, record, row.mRange);
        row.mDistance = camera.mValid && record.mType != LightData::kTypeDirectional ? static_cast<float>((record.mPosition - camera.mEye).Length()) : -1.0f;
        ++total;
        onScreen += row.mOnScreen ? 1 : 0;
        global += IsGlobal(record) ? 1 : 0;
        subtree += IsGlobal(record) ? 0 : 1;
        limited += IsDeferredMain(record) && record.mOutcome.mLimited ? 1 : 0;
        dropped += IsDropped(record) ? 1 : 0;
        forwardLit += record.mForwardSlot >= 0 ? 1 : 0;
        offscreen += record.mOutcome.mOffscreen ? 1 : 0;
        if ((sOnScreenOnly && !row.mOnScreen) || !MatchesFilter(record)) {
            continue;
        }
        sRows.push_back(row);
    }
    ImGui::Text("Всего %u   на экране %u   глобальных %u   по поддереву %u   ограниченных %u   отброшенных %u   в слотах forward %u   вне обхода %u", total, onScreen, global, subtree, limited, dropped, forwardLit, offscreen);
    ImGui::SetItemTooltip("Вне обхода - неподвижные лампы, поданные без блока в обходе главного вида: модель отсечена, а свет попадает в кадр");
    if (gFrameRenderer.IsDeferredLighting()) {
        ImGui::Checkbox("Лампы вне обхода", &gDeferredOffscreenLamps);
        ImGui::SetItemTooltip("Действует только при глобальных лампах");
        ImGui::SameLine();
        ImGui::TextDisabled("в списке неподвижных ламп комнат: %u", static_cast<uint32>(gOffscreenLamps.GetLampCount()));
        ImGui::Checkbox("Лампы тоннелей", &gGraphicsQuality.tunnelLamps);
        ImGui::SetItemTooltip("graphics.quality.tunnelLamps: лампы, нарисованные на текстурах тоннелей");
        ImGui::SameLine();
        ImGui::TextDisabled("известно %u, светят %u", static_cast<uint32>(gPaintedLamps.GetLampCount()), gPaintedLamps.GetLitCount());
        if (ImGui::TreeNode("Параметры ламп тоннелей")) {
            gTunnelLampSettings.DrawUi();
            ImGui::TreePop();
        }
    }
    if (gFrameRenderer.IsDeferredLighting()) {
        const LightClusterStats& clusters = gDeferredRenderer.GetClusterStats();
        ImGui::Text("Кластеры: с источниками %u из %u   номеров %u   наибольший список %u   полных %u   потеряно попаданий %u", clusters.mCells, rhi::kClusterCount, clusters.mIndices, clusters.mPeak, clusters.mOverflowCells, clusters.mDropped);
        ImGui::SetItemTooltip("Полный кластер - список упёрся в предел %u источников, лишние (дальние от камеры) не светят", rhi::kClusterMaxLights);
        if (clusters.mOverflowCells != 0 || clusters.mDropped != 0) {
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.35f, 1.0f), "переполнение");
        }
    }
    if (!camera.mValid) {
        ImGui::TextDisabled("Камеры мира в кадре нет: расстояния и видимость не считаются");
    }
    if (sFrame.empty()) {
        ImGui::TextDisabled("В кадре нет источников света");
        return;
    }

    DrawTable(camera);

    const Row* selected = nullptr;
    for (const Row& row : sRows) {
        if (IsSelected(*row.mRecord)) {
            selected = &row;
        }
    }
    if (sLabelOnScreen) {
        for (const Row& row : sRows) {
            if (row.mOnScreen && row.mRecord->mType != LightData::kTypeDirectional && &row != selected) {
                DebugDrawText(row.mRecord->mPosition, kColorLabelOther, row.mRecord->mName);
            }
        }
    }
    ImGui::Separator();
    if (!selected) {
        ImGui::TextDisabled("Выберите строку: лампа и сфера поддерева рисуются в мире");
        return;
    }
    DrawSelected(camera, *selected);
    ImGui::BeginChild("##details");
    DrawDetails(*selected);
    ImGui::EndChild();
}
