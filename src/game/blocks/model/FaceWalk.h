#pragma once
#include "game/blocks/model/Face.h"
#include "game/blocks/model/ModelElement.h"
#include "graphics/Material.h"
#include "math/Vector3.h"

namespace facewalk {

// Вершина треугольника грани: положение в осях модели и развёртка
struct Corner {
    Vector3 pos;
    float u {};
    float v {};
};

// Обход треугольников элемента модели: список индексов kElementIndexed или грани (полоса или веер, свои UV у граней
// с kHasUV). accept(материал) отбирает грани, emit(материал, три вершины) получает каждый треугольник отобранных
template <typename Accept, typename Emit>
void ForEachTriangle(const ModelElement& element, const Material* materials, Accept accept, Emit emit) {
    if (!materials || !element.mVertices) {
        return;
    }
    const MeshVertex* const verts = element.mVertices;
    const auto corner             = [&](uint32 index, float u, float v) { return Corner {verts[index].mPos, u, v}; };
    if (element.mRenderFlag == ModelElement::kElementIndexed) {
        const Material& material = materials[element.mMaterialId];
        if (!accept(material) || !element.mPrimData.mIndices) {
            return;
        }
        const uint16* indices = element.mPrimData.mIndices;
        for (uint32 i = 0; i + 2 < element.mPrimData.mVertsCount; i += 3) {
            const MeshVertex& a      = verts[indices[i]];
            const MeshVertex& b      = verts[indices[i + 1]];
            const MeshVertex& c      = verts[indices[i + 2]];
            const Corner triangle[3] = {{a.mPos, a.mU, a.mV}, {b.mPos, b.mU, b.mV}, {c.mPos, c.mU, c.mV}};
            emit(material, triangle);
        }
        return;
    }
    if (!element.mFaces) {
        return;
    }
    for (int32 f = 0; f < element.mFacesCount; ++f) {
        const Face& face         = element.mFaces[f];
        const Material& material = materials[face.mMaterialId];
        if (!accept(material)) {
            continue;
        }
        const bool ownUv  = (face.mFormat & Face::kHasUV) != 0;
        const bool strip  = (face.mFormat & Face::kStrip) != 0;
        const auto vertex = [&](int32 k) {
            const MeshVertex& v = verts[face.mIndices[k]];
            return ownUv ? corner(face.mIndices[k], face.mTexU[k * face.mTexLayers], face.mTexV[k * face.mTexLayers]) : corner(face.mIndices[k], v.mU, v.mV);
        };
        for (int32 i = 0; i + 2 < face.mVertsCount; ++i) {
            const Corner triangle[3] = {vertex(strip ? i : 0), vertex(i + 1), vertex(i + 2)};
            emit(material, triangle);
        }
    }
}

} // namespace facewalk
