#include "game/vehicle/VehicleNodes.h"

#include "core/GameApp.h" // SetupSinTableAndOthers
#include "core/Log.h"
#include "game/blocks/BlockContainer.h"
#include "game/blocks/BlockLamp.h"
#include "game/blocks/BlockRef.h"
#include "game/blocks/BlockSpace.h"
#include "game/core/CabChan.h"
#include "game/core/TheGame.h"
#include "game/items/MovingItem.h" // MovingItem::InitNetIds (старт сессии)
#include "game/vehicle/VehicleGlobals.h"
#include "game/vehicle/tech/TechData.h"
#include "game/vehicle/tech/TechDataLoader.h"
#include "game/world/NamedResourceStorage.h"
#include "graphics/GfxSurface.h"
#include "io/FilePath.h"
#include "io/Ini.h"
#include "math/EngineAxes.h"
#include "platform/Platform.h"

#include <stdio.h>
#include <string.h>

// 0x4E47F0. Буфер сообщения - 200 байт на стеке
BlockBase* FindNodeByName(BlockContainer* container, const char* name, const char* prefix) {
    BlockBase* const found = BlockContainer::FindBlockByName(container, name);
    if (found == nullptr) {
        char msg[200];
        size_t len = 0;
        if (prefix != nullptr) {
            snprintf(msg, sizeof(msg), "%s\n", prefix);
            len = strlen(msg);
        }
        if (container == nullptr) {
            snprintf(msg + len, sizeof(msg) - len, "There is NO any node with name \"%s\" in the B3D ", name);
        } else {
            snprintf(msg + len, sizeof(msg) - len, "There is NO any node with name \"%s\" in the node \"%s\" ", name, container->mName);
        }
        WriteLogError(msg);
    }
    return found;
}

// 0x4E46AB - не возвращается (WriteLogError). Буфер - 152 байта
void PrintBlockNameType(BlockBase* block, const char* what) {
    char msg[152];
    if (block == nullptr) {
        sprintf(msg, "\n node==NULL/%s\n", what);
    } else {
        sprintf(msg, "\n %s (type==%d) %s\n", block->mName, static_cast<int>(block->mType), what);
    }
    WriteLogError(msg);
}

// 0x5E1960 - поза BlockSpace в out (сырая копия mMatrix, без ветки по режиму). Для блока не типа 6 out не трогается:
// инициализировать его обязан вызывающий. space на null не проверяется
void GetBlockSpaceMatrix(BlockSpace* space, Matrix* out) {
    if (space->mType == BlockType::Space) {
        space->CopyMatrix(out);
    }
}

// 0x4E48AC SetCaseSwitch

void SetCaseSwitch(BlockBase* node, int32 index) {
    if (!node) {
        PrintBlockNameType(node, "SetCaseSwitch");
    }
    if (node->mType != BlockType::Ref) {
        PrintBlockNameType(node, "SetCaseSwitch (n->getType()!=ntCase)");
    }
    if (index < 0 || index >= node->GetSubBlocksCount()) {
        char msg[100];
        sprintf(msg, "SetCaseSwitch. i==%d.(i<0||i>=%d)", index, node->GetSubBlocksCount());
        PrintBlockNameType(node, msg);
    }
    BlockRef::SetActiveList(node, index);
}

// 0x4E4A1A - GetBlockSpaceMatrix плюс две диагностические печати. При space == nullptr тело печатает предупреждение
// и идёт дальше: следующая строка разыменовывает указатель
void BlockSpaceGetTheMatrix(BlockSpace* space, Matrix* out) {
    if (!space) {
        PrintBlockNameType(space, "GetRelSpace");
    }
    if (space->mType != BlockType::Space) {
        PrintBlockNameType(space, "GetRelSpace(n->getType()!=ntSpace)");
    }
    GetBlockSpaceMatrix(space, out);
}

// Загруженная по требованию qhdll.dll: строит плоскости столкновения по углам и
// САМА дописывает ключи CollisionPlane0..N в .tch, результата не возвращает.
typedef void (*MakeQhPlanesProc)(Vector3* corners, int32 count, const char* tchFile, const char* section);

namespace {

int MarkHeadlightLampCallback(BlockBase* block, void*) {
    if (block->mType == BlockType::Lamp) {
        static_cast<BlockLamp*>(block)->mVehicleHeadlight = true;
    }
    return -1;
}

// Помечает все лампы под ключом фар модели, во всех списках: у части моделей
// (BmwM5, BmwM5police) по паре lamp/lamp1 в каждой фаре, а игра ведёт только
// последнюю найденную пару, остальные светят с параметрами из файла
void MarkHeadlightLamps(BlockBase* frontFara) {
    BlockBase* root = frontFara;
    for (BlockBase* block = frontFara; block; block = block->mParentBlock) {
        if (block->mType == BlockType::Ref && block->mName && !strcmp(block->mName, "refer_HeadLightKey")) {
            root = block;
            break;
        }
    }
    root->TraverseTree(MarkHeadlightLampCallback, nullptr);
}

} // namespace

// 0x53FD60 InitVehicleNodes. Всё, что связано с .tch (загрузка qhdll.dll, запись AddColPnts, вызов make_qh_planes,
// перегенерация кэша в хвосте), исполняется только при gTechCacheValid == 0; в поставке кэш vehicle.tech валиден,
// и qhdll.dll (её в поставке нет) не грузится
BlockBase* InitVehicleNodes() {
    MakeQhPlanesProc makeQhPlanes = nullptr;
    void* qhLib                   = nullptr;

    // --- P0. qhull только на пути перегенерации кэша ---
    if (!gTechCacheValid) {
        qhLib = platform::LoadDynamicLibrary("qhdll.dll");
        if (!qhLib) {
            WriteLogError("qhdll.dll NOT FOUND");
        }
        makeQhPlanes = reinterpret_cast<MakeQhPlanesProc>(platform::FindLibrarySymbol(qhLib, "make_qh_planes"));
        if (!makeQhPlanes) {
            WriteLogError("make_qh_planes in qhdll.dll NOT FOUND");
        }
    }

    // Буферы и рабочая матрица живут вне цикла: содержимое переносится между записями, но каждый читатель успевает
    // записать своё раньше, чем прочитает
    char prefix[32];
    char msg[300];
    Matrix scratch;

    for (int32 recIdx = 0; recIdx < gTechDataCount; ++recIdx) {
        TechData& td     = gTechData[recIdx];
        VehicleNodes& vn = gVehicleNodes[recIdx];

        // --- P1. Узел машины ---
        strcpy(prefix, td.mResourcePrefix);
        char* const carNode = td.mCarNode;
        vn.mCarNode         = BlockContainer::FindBlockByName<BlockContainer>(nullptr, carNode);
        if (!vn.mCarNode) {
            sprintf(msg, "There is No the node of Vehicle #%d with name \"%s\" in B3D file", recIdx + 1, carNode);
            WriteLogError(msg);
        }

        // --- P2. Колёсные пространства ---
        // rearY/forwY - продольная (Y) вилка колёс, накопленная по усечённой до целого координате центра колеса;
        // используется дальше в P5
        td.mNumWheelSlots = 0;
        td.mNumWheels     = 0;
        float rearY       = 100.0f;
        float forwY       = -100.0f;
        for (int8 wheel = 0; wheel < 8; ++wheel) {
            sprintf(msg, "%sWheel%dSpace", prefix, wheel);
            BlockSpace* space     = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
            vn.mWheelSpace[wheel] = space;
            if (space && td.mNumWheelSlots == td.mNumWheels) {
                GetBlockSpaceMatrix(space, &vn.mWheelMatrix[wheel]);
                // усечение к целому
                const float y = static_cast<float>(static_cast<int32>(vn.mWheelMatrix[wheel].pos.y));
                // NaN уходит мимо записи
                if (rearY > y) {
                    rearY = y;
                }
                // NaN записывается
                if (!(forwY >= y)) {
                    forwY = y;
                }
                ++td.mNumWheels;
            } else {
                // Предупреждения о ненайденных колёсах; WriteLogError не возвращается, первое же сообщение обрывает загрузку
                if (wheel < 2 && td.mTechClass == kTechClassSemiTrailers) {
                    char warn[200];
                    snprintf(warn, sizeof(warn), "There was NOT found the wheel space with name \"%s\"", msg);
                    WriteLogError(warn);
                }
                if (wheel < 4) {
                    // Классы перечислены поимённо (4, 2, 1, 0), а не диапазоном
                    const int32 techClass = td.mTechClass;
                    if (techClass == kTechClassTrailers || techClass == kTechClassTractors || techClass == kTechClassLorries || techClass == kTechClassCars) {
                        char warn[200];
                        snprintf(warn, sizeof(warn), "There was NOT found the wheel space with name \"%s\"", msg);
                        WriteLogError(warn);
                    }
                }
                sprintf(msg, "%sAddWheel%dSpace", prefix, wheel);
                BlockSpace* addSpace  = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
                vn.mWheelSpace[wheel] = addSpace;
                if (!addSpace) {
                    break;
                }
                GetBlockSpaceMatrix(addSpace, &vn.mWheelMatrix[wheel]);
            }
            ++td.mNumWheelSlots;
        }

        if (td.mBodyMass == 0.0f) {
            sprintf(msg, "There is NO body MASS of the Vehicle with name \"%s\" in vehicles.tech file", carNode);
            WriteLogError(msg);
        }

        // --- P3. Матрица центра масс и точки подвески mRs ---
        if (td.mCenterMassSet) {
            vn.mCenterMassMatrix    = td.mMatrix;
            vn.mCenterMassMatrixInv = vn.mCenterMassMatrix.GetInverse();

            // Гейт "все четыре rs заданы в .tch": иначе достраиваем их из геометрии
            if (!td.mRsAllSet) {
                for (int32 w = 0; w < td.mNumWheelSlots; ++w) {
                    // Разнос пятна контакта поперёк машины: чётное колесо - влево
                    // (-gWorldRight), нечётное - вправо; колёса 0/1 берут переднюю
                    // толщину, остальные - заднюю
                    float ox;
                    float oy;
                    float oz;
                    if (w == 0) {
                        const float thick = td.mFrontWheelThickness;
                        const float ny    = -gWorldRight.y;
                        const float nz    = -gWorldRight.z;
                        ox                = -gWorldRight.x * thick;
                        oy                = thick * ny;
                        oz                = thick * nz;
                    } else if (w == 1) {
                        const float thick = td.mFrontWheelThickness;
                        ox                = thick * gWorldRight.x;
                        oy                = thick * gWorldRight.y;
                        oz                = thick * gWorldRight.z;
                    } else if ((w & 1) != 0) {
                        const float thick = td.mRearWheelThickness;
                        ox                = thick * gWorldRight.x;
                        oy                = thick * gWorldRight.y;
                        oz                = thick * gWorldRight.z;
                    } else {
                        const float thick = td.mRearWheelThickness;
                        const float ny    = -gWorldRight.y;
                        const float nz    = -gWorldRight.z;
                        ox                = thick * -gWorldRight.x;
                        oy                = thick * ny;
                        oz                = thick * nz;
                    }

                    const Vector3& wheelPos = vn.mWheelMatrix[w].pos;
                    const float px          = ox + wheelPos.x;
                    const float py          = oy + wheelPos.y;
                    const float pz          = oz + wheelPos.z;
                    // Колёса сверх mNumWheels (найденные как AddWheel) уезжают в
                    // отдельный массив mAuxWheelRs
                    if (w >= td.mNumWheels) {
                        Vector3& dst = td.mAuxWheelRs[w - td.mNumWheels];
                        dst.x        = px;
                        dst.y        = py;
                        dst.z        = pz;
                    } else {
                        Vector3& dst = td.mRs[w];
                        dst.x        = px;
                        dst.y        = py;
                        dst.z        = pz;
                    }
                }

                // "Пятый rs" - верхнее седло, опущенное к уровню первого колеса
                if (td.mNumWheels < 8) {
                    td.mRs[td.mNumWheels]   = td.mTopSaddle;
                    td.mRs[td.mNumWheels].z = static_cast<float>(td.mRs[0].z - 0.4);
                }
            }
        } else {
            // ЦМ в .tch не задан - строим матрицу трансляции по первому колесу,
            // сдвинутому на половину толщины к центру, минус mRs[0].
            const float thick       = td.mFrontWheelThickness;
            const float mulX        = thick * gWorldRight.x;
            const float mulY        = thick * gWorldRight.y;
            const float rsX         = td.mRs[0].x;
            const float rsY         = td.mRs[0].y;
            const float rsZ         = td.mRs[0].z;
            const float halfX       = mulX * 0.5f;
            const float halfY       = mulY * 0.5f;
            const Vector3& wheelPos = vn.mWheelMatrix[0].pos;
            const float dx          = (wheelPos.x - halfX) - rsX;
            const float dy          = (wheelPos.y - halfY) - rsY;
            // X и Y округляются к float дважды (произведение и разность), Z - один раз, поэтому Z считается в double
            const float dz          = static_cast<float>(static_cast<double>(wheelPos.z) - static_cast<double>(thick) * static_cast<double>(gWorldRight.z) * 0.5 - static_cast<double>(rsZ));
            vn.mCenterMassMatrix    = Matrix::Translation(dx, dy, dz);
            vn.mCenterMassMatrixInv = vn.mCenterMassMatrix.GetInverse();
        }

        // --- P4. Габаритные точки в .tch + qhull (только без валидного кэша) ---
        if (makeQhPlanes) {
            FilePath::ClearReadOnly(td.mTechFile);
            int32 colPntIdx = 0;
            for (int8 i = 0; i < td.mNumWheels; ++i) {
                // Берутся только две первые и две последние оси
                if (i < 2 || i >= td.mNumWheels - 2) {
                    const float radius = td.mWheelRadius;
                    const float upX    = gWorldUp.x * radius;
                    const float upY    = gWorldUp.y * radius;
                    const Vector3& rs  = td.mRs[i];
                    const float cx     = rs.x - upX;
                    const float cy     = rs.y - upY;
                    // Z - снова одной цепочкой в double, как в P3
                    const float cz  = static_cast<float>(static_cast<double>(rs.z) - static_cast<double>(radius) * static_cast<double>(gWorldUp.z));
                    Vector3& corner = td.mCornerMark[td.mCornerMarkCount];
                    corner.x        = cx;
                    corner.y        = cy;
                    corner.z        = cz;

                    char keyName[100];
                    char value[100];
                    sprintf(keyName, "AddColPnts%d", colPntIdx);
                    sprintf(value, "%f %f %f", cx, cy, cz);
                    ++colPntIdx;
                    if (!IniWriteString(td.mSectionTech, keyName, value, td.mTechFile)) {
                        char err[300];
                        sprintf(err, "InitVehicleNodes: Error#1 while writing \n%s  [%s] \n%s", td.mTechFile, td.mSectionTech, strerror(static_cast<int>(platform::LastSystemError())));
                        WriteLogError(err);
                    }
                    ++td.mCornerMarkCount;
                }
            }
            // Остаток ключей гасится пустым значением - до восьми штук
            while (colPntIdx < 8) {
                char keyName[100];
                sprintf(keyName, "AddColPnts%d", colPntIdx);
                if (!IniWriteString(td.mSectionTech, keyName, nullptr, td.mTechFile)) {
                    char err[300];
                    sprintf(err, "InitVehicleNodes: Error while writing #2\n%s : [%s] \n%s", td.mSectionTech, td.mTechFile, strerror(static_cast<int>(platform::LastSystemError())));
                    WriteLogError(err);
                }
                ++colPntIdx;
            }
            makeQhPlanes(td.mCornerMark, td.mCornerMarkCount, td.mTechFile, td.mSectionTech);
        }

        // --- P5. Диагностика "ЦМ / точка загрузки вне шасси" ---
        // Формы !(a >= b) пропускают NaN, прямые a > b - нет
        const float centerMassY = td.mMatrix.pos.y;
        const int32 techClass   = td.mTechClass;
        const float cargoY      = td.mCargoBottomCenter.y;
        // 10%% допуск от продольной базы; допуск держится в double, округляются только границы
        const double margin   = (static_cast<double>(forwY) - static_cast<double>(rearY)) * 0.1;
        const float rearLimit = static_cast<float>(margin + rearY);
        const float forwLimit = static_cast<float>(forwY - margin);
        if (techClass != kTechClassSemiTrailers) {
            bool centerMassOut = false;
            bool cargoOut      = false;
            if (!(centerMassY >= rearLimit)) {
                centerMassOut = true;
            } else {
                bool report = false;
                if (centerMassY > forwLimit) {
                    report = true;
                } else if (!(cargoY >= rearY)) {
                    report = (techClass == kTechClassLorries || techClass == kTechClassTrailers);
                } else if (cargoY > forwY) {
                    report = (techClass == kTechClassLorries || techClass == kTechClassTrailers);
                }
                if (report) {
                    if (centerMassY > forwLimit) {
                        centerMassOut = true;
                    } else {
                        cargoOut = true;
                    }
                }
            }
            if (cargoOut) {
                sprintf(msg, "Cargo Load Point of %s is out of chassis\n(clp=%f forw=%f rear=%f)", prefix, cargoY, forwY, rearY);
                WriteLogError(msg);
            } else if (centerMassOut) {
                sprintf(msg, "Center Mass of %s is out of chassis -10%% \n(cm=%f forw=%f rear=%f)", prefix, centerMassY, forwLimit, rearLimit);
                WriteLogError(msg);
            }
        }
        if (td.mTechClass == kTechClassSemiTrailers) {
            // У полуприцепа роль передней границы играет верхнее седло
            const float saddleY = td.mTopSaddle.y;
            bool centerMassOut  = false;
            bool cargoOut       = false;
            if (!(centerMassY >= rearLimit)) {
                centerMassOut = true;
            } else {
                bool report = false;
                if (centerMassY > saddleY) {
                    report = true;
                } else if (!(cargoY >= rearY)) {
                    report = true;
                } else if (cargoY > saddleY) {
                    report = true;
                }
                if (report) {
                    if (centerMassY > saddleY) {
                        centerMassOut = true;
                    } else {
                        cargoOut = true;
                    }
                }
            }
            if (cargoOut) {
                sprintf(msg, "Cargo Load Point of %s is out of chassis \n(clp=%f forw=%f rear=%f)", prefix, cargoY, saddleY, rearY);
                WriteLogError(msg);
            } else if (centerMassOut) {
                sprintf(msg, "Center Mass of %s is out of chassis -10%% \n(cm=%f forw=%f rear=%f)", prefix, centerMassY, saddleY, rearY);
                WriteLogError(msg);
            }
        }

        // --- P6. Центр столкновения и booth ---
        vn.mCollisionCenter = td.mCollisionCenter;
        if (td.mTechClass == kTechClassSemiTrailers || td.mTechClass == kTechClassTrailers) {
            vn.mBoothSpace  = nullptr;
            vn.mBoothMatrix = gIdentityMatrix;
        } else {
            // Префикс берётся прямо из записи, а не из копии prefix
            sprintf(msg, "%sBoothSpace", td.mResourcePrefix);
            BlockSpace* booth = static_cast<BlockSpace*>(FindNodeByName(nullptr, msg, nullptr));
            vn.mBoothSpace    = booth;
            if (!booth) {
                vn.mBoothMatrix = gIdentityMatrix;
            } else {
                GetBlockSpaceMatrix(booth, &vn.mBoothMatrix);
            }
        }

        // --- P7. Фары ---
        if (td.mTechClass != kTechClassSemiTrailers && td.mTechClass != kTechClassTrailers) {
            // Правого аналога "%sFFaraR" нет
            sprintf(msg, "%sFFaraL", prefix);
            BlockContainer* frontFara =
                static_cast<BlockContainer*>(FindNodeByName(nullptr, msg, nullptr));
            vn.mFaraLamp  = BlockContainer::FindBlockByName(frontFara, "lamp");
            vn.mFaraLamp1 = BlockContainer::FindBlockByName(frontFara, "lamp1");
            // Вертолёту лучей фар Vehicle::AddDeferredLights не подаёт - прожектор остаётся
            if (td.mTechClass != kTechClassHelicopters && frontFara) {
                MarkHeadlightLamps(frontFara);
            }
        }

        sprintf(msg, "%sBFaraL", prefix);
        BlockContainer* backFaraL =
            BlockContainer::FindBlockByName<BlockContainer>(nullptr, msg);
        if (backFaraL) {
            vn.mStopFaraL      = BlockContainer::FindBlockByName(backFaraL, "StopFaraKeyL");
            vn.mBackFaraL      = BlockContainer::FindBlockByName(backFaraL, "BackFaraKeyL");
            vn.mReflFaraKeyBL  = BlockContainer::FindBlockByName(backFaraL, "ReflFaraKeyB");
            vn.mReflFaraKeyL   = BlockContainer::FindBlockByName(backFaraL, "ReflFaraKey");
            vn.mReflFaraKeyBGL = BlockContainer::FindBlockByName(backFaraL, "ReflFaraKeyBG");
            vn.mReflFaraBWL    = BlockContainer::FindBlockByName(backFaraL, "ReflFaraBW");
            vn.mReflFaraBL     = BlockContainer::FindBlockByName(backFaraL, "ReflFaraB");
            vn.mReflFaraBGL    = BlockContainer::FindBlockByName(backFaraL, "ReflFaraBG");
        } else {
            vn.mStopFaraL      = nullptr;
            vn.mBackFaraL      = nullptr;
            vn.mReflFaraKeyBL  = nullptr;
            vn.mReflFaraKeyL   = nullptr;
            vn.mReflFaraKeyBGL = nullptr;
            vn.mReflFaraBWL    = nullptr;
            vn.mReflFaraBL     = nullptr;
            vn.mReflFaraBGL    = nullptr;
        }

        sprintf(msg, "%sBFaraR", prefix);
        BlockContainer* backFaraR =
            BlockContainer::FindBlockByName<BlockContainer>(nullptr, msg);
        if (backFaraR) {
            vn.mStopFaraR      = BlockContainer::FindBlockByName(backFaraR, "StopFaraKeyR");
            vn.mBackFaraR      = BlockContainer::FindBlockByName(backFaraR, "BackFaraKeyR");
            vn.mReflFaraKeyBR  = BlockContainer::FindBlockByName(backFaraR, "ReflFaraKeyB");
            vn.mReflFaraKeyR   = BlockContainer::FindBlockByName(backFaraR, "ReflFaraKey");
            vn.mReflFaraKeyBGR = BlockContainer::FindBlockByName(backFaraR, "ReflFaraKeyBG");
            vn.mReflFaraBWR    = BlockContainer::FindBlockByName(backFaraR, "ReflFaraBW");
            vn.mReflFaraBR     = BlockContainer::FindBlockByName(backFaraR, "ReflFaraB");
            vn.mReflFaraBGR    = BlockContainer::FindBlockByName(backFaraR, "ReflFaraBG");
        } else {
            vn.mStopFaraR      = nullptr;
            vn.mBackFaraR      = nullptr;
            vn.mReflFaraKeyBR  = nullptr;
            vn.mReflFaraKeyR   = nullptr;
            vn.mReflFaraKeyBGR = nullptr;
            vn.mReflFaraBWR    = nullptr;
            vn.mReflFaraBR     = nullptr;
            vn.mReflFaraBGR    = nullptr;
        }

        // --- P8. Столкновение, повреждение колёс, габаритные огни ---
        // Матрица сначала обнуляется поэлементно, затем в неё копируется единичная
        float* row = &scratch.right.x;
        for (int32 i = 4; i != 0; --i) {
            row[0] = 0.0f;
            row[1] = 0.0f;
            row[2] = 0.0f;
            row += 3;
        }
        scratch = gIdentityMatrix;

        sprintf(msg, "hit_%s", prefix);
        BlockContainer* hitNode =
            static_cast<BlockContainer*>(FindNodeByName(nullptr, msg, prefix));
        vn.mHitNode      = hitNode;
        vn.mCollisionKey = FindNodeByName(hitNode, "CollisionKey", prefix);
        for (int8 w = 0; w < td.mNumWheelSlots; ++w) {
            char damageKey[100];
            // Результат этого sprintf не используется
            sprintf(msg, "%swheel%d", prefix, w);
            sprintf(damageKey, "DamageWheel%dKey", w);
            vn.mWheelDamageState[w] = 0;
            vn.mDamageWheelKey[w]   = FindNodeByName(nullptr, damageKey, prefix);
        }

        for (int32 i = 0; i < 4; ++i) {
            const char* keyName = nullptr;
            switch (i) {
                case 0:
                    keyName = "FGLKey";
                    break;
                case 1:
                    keyName = "FGRKey";
                    break;
                case 2:
                    keyName = "BGLKey";
                    break;
                case 3:
                    keyName = "BGRKey";
                    break;
                default:
                    break; // недостижимо
            }
            if (keyName) {
                strcpy(msg, keyName);
            }
            vn.mGlowKey[i] = BlockContainer::FindBlockByName(nullptr, msg);
        }

        vn.mTestKey   = BlockContainer::FindBlockByName(vn.mCarNode, "TestKey");
        vn.mGlowFLKey = BlockContainer::FindBlockByName(vn.mCarNode, "GlowFLKey");
        vn.mGlowFRKey = BlockContainer::FindBlockByName(vn.mCarNode, "GlowFRKey");

        // --- P9/P10. Кабина и приборка (у прицепов не трогаются вовсе) ---
        char* cabPrefix = td.mResourcePrefixCab;
        sprintf(msg, "%sCab", td.mResourcePrefixCab);
        if (td.mTechClass != kTechClassSemiTrailers && td.mTechClass != kTechClassTrailers) {
            BlockBase* cab = BlockContainer::FindBlockByName(nullptr, msg);
            vn.mCabNode    = static_cast<BlockContainer*>(cab);
            if (!cab) {
                // Фолбэк на кабину первого тягача. Перезаписывается поле префикса в самой записи техданных, а не локальная копия
                char cabName[100];
                strcpy(cabPrefix, gTechData[gTechClassFirst[2] + 1].mResourcePrefixCab);
                sprintf(cabName, "%sCab", cabPrefix);
                BlockBase* fallback = BlockContainer::FindBlockByName(nullptr, cabName);
                vn.mCabNode         = static_cast<BlockContainer*>(fallback);
                if (!fallback) {
                    sprintf(msg, "In b3d there is no Cab node \"%s\"", cabName);
                    WriteLogError(msg);
                }
                // Заодно перенимаются окна кабины, шкалы приборов и углы шеи
                const int32 donor     = gTechClassFirst[2] + 1;
                td.mCabFrontWindow[0] = gTechData[donor].mCabFrontWindow[0];
                td.mCabFrontWindow[1] = gTechData[donor].mCabFrontWindow[1];
                td.mCabFrontWindow[2] = gTechData[donor].mCabFrontWindow[2];
                td.mCabFrontWindow[3] = gTechData[donor].mCabFrontWindow[3];
                td.mSpeedScaleX       = gTechData[donor].mSpeedScaleX;
                td.mSpeedScaleY       = gTechData[donor].mSpeedScaleY;
                td.mTachScaleX        = gTechData[donor].mTachScaleX;
                td.mTachScaleY        = gTechData[donor].mTachScaleY;
                td.mFuelScale         = gTechData[donor].mFuelScale;
                // Копия идёт сквозной по шести float'ам mCabRWindow+mCabLWindow
                float* dst       = &td.mCabLWindow.x;
                const float* src = &gTechData[donor].mCabLWindow.x;
                for (int32 i = 3; i != 0; --i) {
                    dst[-3] = src[-3];
                    dst[0]  = src[0];
                    ++src;
                    ++dst;
                }
                for (int32 i = 0; i < 7; ++i) {
                    td.mDriversNeckAngles[i] = gTechData[donor].mDriversNeckAngles[i];
                }
            }

            sprintf(msg, "%sTachoSpace", cabPrefix);
            vn.mTachoSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
            sprintf(msg, "%sSpeedSpace", cabPrefix);
            vn.mSpeedSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
            sprintf(msg, "%sFuelArrowSpace", cabPrefix);
            vn.mFuelArrowSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);

            if (vn.mTachoSpace) {
                BlockSpaceGetTheMatrix(vn.mTachoSpace, &vn.mTachoMatrix);
                vn.mTachoMatrixValid = 1;
            } else {
                vn.mTachoMatrix      = gIdentityMatrix;
                vn.mTachoMatrixValid = 0;
            }
            if (vn.mSpeedSpace) {
                BlockSpaceGetTheMatrix(vn.mSpeedSpace, &vn.mSpeedMatrix);
                vn.mSpeedMatrixValid = 1;
            } else {
                vn.mSpeedMatrix      = gIdentityMatrix;
                vn.mSpeedMatrixValid = 0;
            }
            if (vn.mFuelArrowSpace) {
                BlockSpaceGetTheMatrix(vn.mFuelArrowSpace, &vn.mFuelArrowMatrix);
                vn.mFuelArrowMatrixValid = 1;
            } else {
                vn.mFuelArrowMatrix      = gIdentityMatrix;
                vn.mFuelArrowMatrixValid = 0;
            }
        }

        // --- P11. Ресурсы класса машины + милицейские ключи ---
        sprintf(msg, "%s_car_cl", td.mResourcePrefix);
        vn.mCarClassRes[0]  = NamedResourceStorage::GetByName<OvlBase>(msg);
        vn.mCarClassFlag[0] = 0;
        if (vn.mCarClassRes[0]) {
            for (int32 i = 1; i < 6; ++i) {
                vn.mCarClassRes[i]  = nullptr;
                vn.mCarClassFlag[i] = 0;
            }
        } else {
            // Единого ресурса нет - берём шесть пронумерованных
            for (int32 i = 0; i < 6; ++i) {
                sprintf(msg, "%s%d_car_cl", td.mResourcePrefix, i + 1);
                vn.mCarClassRes[i]  = NamedResourceStorage::GetByName<OvlBase>(msg);
                vn.mCarClassFlag[i] = 0;
            }
        }

        vn.mCopSirenKey = BlockContainer::FindBlockByName(vn.mCarNode, "CopSirenKey");
        vn.mCopLightKey = BlockContainer::FindBlockByName(vn.mCarNode, "CopLightKey");
        vn.mSupportKey  = BlockContainer::FindBlockByName(vn.mCarNode, "SupportKey");

        // --- P12. Проблесковые маячки ---
        for (int32 i = 0; i < 3; ++i) {
            char spaceName[100];
            sprintf(spaceName, "%scgRedSpace%d", td.mResourcePrefix, i + 1);
            BlockSpace* red   = BlockContainer::FindBlockByName<BlockSpace>(nullptr, spaceName);
            vn.mCgRedSpace[i] = red;
            if (red) {
                GetBlockSpaceMatrix(red, &scratch);
                vn.mCgRedPos[i] = scratch.pos;
            } else {
                vn.mCgRedPos[i] = gZeroVector;
            }

            sprintf(spaceName, "%scgBlueSpace%d", td.mResourcePrefix, i + 1);
            BlockSpace* blue   = BlockContainer::FindBlockByName<BlockSpace>(nullptr, spaceName);
            vn.mCgBlueSpace[i] = blue;
            if (blue) {
                GetBlockSpaceMatrix(blue, &scratch);
                vn.mCgBluePos[i] = scratch.pos;
            } else {
                vn.mCgBluePos[i] = gZeroVector;
            }
        }

        sprintf(msg, "%sclRedSpace", td.mResourcePrefix);
        vn.mClRedSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mClRedSpace) {
            GetBlockSpaceMatrix(vn.mClRedSpace, &scratch);
            vn.mClRedPos = scratch.pos;
        } else {
            vn.mClRedPos = gZeroVector;
        }

        sprintf(msg, "%sclBlueSpace", td.mResourcePrefix);
        vn.mClBlueSpace = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mClBlueSpace) {
            GetBlockSpaceMatrix(vn.mClBlueSpace, &scratch);
            vn.mClBluePos = scratch.pos;
        } else {
            vn.mClBluePos = gZeroVector;
        }

        // --- P13. Иконка и зеркальные отражения света ---
        vn.mIconKey = BlockContainer::FindBlockByName(nullptr, "IconKey");

        sprintf(msg, "%sHLRSpaceL", td.mResourcePrefix);
        vn.mHlrSpaceL = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mHlrSpaceL) {
            GetBlockSpaceMatrix(vn.mHlrSpaceL, &vn.mHlrMatrixL);
        } else {
            vn.mHlrMatrixL = gIdentityMatrix;
        }

        sprintf(msg, "%sHLRSpaceR", td.mResourcePrefix);
        vn.mHlrSpaceR = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mHlrSpaceR) {
            GetBlockSpaceMatrix(vn.mHlrSpaceR, &vn.mHlrMatrixR);
        } else {
            vn.mHlrMatrixR = gIdentityMatrix;
        }

        // Имя собирается и тут же затирается следующим sprintf'ом в тот же буфер
        sprintf(msg, "%sHLRSpaceL", td.mResourcePrefix);
        sprintf(msg, "%sBLRSpaceL", td.mResourcePrefix);
        vn.mBlrSpaceL = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mBlrSpaceL) {
            GetBlockSpaceMatrix(vn.mBlrSpaceL, &vn.mBlrMatrixL);
        } else {
            vn.mBlrMatrixL = gIdentityMatrix;
        }

        sprintf(msg, "%sBLRSpaceR", td.mResourcePrefix);
        vn.mBlrSpaceR = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mBlrSpaceR) {
            GetBlockSpaceMatrix(vn.mBlrSpaceR, &vn.mBlrMatrixR);
        } else {
            vn.mBlrMatrixR = gIdentityMatrix;
        }

        sprintf(msg, "%sSLRSpaceL", td.mResourcePrefix);
        vn.mSlrSpaceL = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mSlrSpaceL) {
            GetBlockSpaceMatrix(vn.mSlrSpaceL, &vn.mSlrMatrixL);
        } else {
            vn.mSlrMatrixL = gIdentityMatrix;
        }

        sprintf(msg, "%sSLRSpaceR", td.mResourcePrefix);
        vn.mSlrSpaceR = BlockContainer::FindBlockByName<BlockSpace>(nullptr, msg);
        if (vn.mSlrSpaceR) {
            GetBlockSpaceMatrix(vn.mSlrSpaceR, &vn.mSlrMatrixR);
        } else {
            vn.mSlrMatrixR = gIdentityMatrix;
        }

        vn.mTextureMirrorKey = BlockContainer::FindBlockByName(vn.mCarNode, "TextureMirrorKey");
    }

    // --- P14. Перегенерация кэша (только без валидного кэша) ---
    if (qhLib) {
        platform::FreeDynamicLibrary(qhLib);
    }
    if (!gTechCacheValid) {
        platform::SleepMs(12000);
        ReadTch(gTechFilePath, 1);
        TechDataCopySectionNames();
        LoadTchFileTechData(gTechFilePath, 0);
        // Строка игры в CP1251: "Необходимо запуститься ещё раз из-за пересборки vehicles.tech". Байты дословные:
        // err.log читается однобайтовой кодировкой. WriteLogError не возвращается
        WriteLogError("\xCD\xE5\xEE\xE1\xF5\xEE\xE4\xE8\xEC\xEE\x20"
                      "\xE7\xE0\xEF\xF3\xF1\xF2\xE8\xF2\xFC\xF1\xFF\x20"
                      "\xE5\xF9\xB8\x20\xF0\xE0\xE7\x20\xE8\xE7\x2D\xE7\xE0\x20"
                      "\xEF\xE5\xF0\xE5\xF1\xE1\xEE\xF0\xEA\xE8\x20vehicles.tech");
    }

    // --- P15. Глобальные (не пер-tech) узлы и звуки ---
    // Имена привязок гудков отражают роль у потребителя, поэтому "обычный" гудок берётся из "carhornSound"
    gK50Node            = BlockContainer::FindBlockByName(nullptr, "k50");
    gK50CarClassRes     = NamedResourceStorage::GetByName<OvlBase>("k50_car_cl");
    gUnk6EF210          = 0;
    gCopGlowRed         = BlockContainer::FindBlockByName(nullptr, "CopGlowRed");
    gCopGlowBlue        = BlockContainer::FindBlockByName(nullptr, "CopGlowBlue");
    gSwitchFlameNode    = BlockContainer::FindBlockByName(nullptr, "SwitchFlame");
    gShieldSound        = NamedResourceStorage::GetByName<Sound>("shieldSound");
    gHornSound          = NamedResourceStorage::GetByName<Sound>("carhornSound");
    gHornSoundHeavy     = NamedResourceStorage::GetByName<Sound>("hornSound");
    gHornSoundBig       = NamedResourceStorage::GetByName<Sound>("bighornSound");
    gHornSoundSpecial   = NamedResourceStorage::GetByName<Sound>("hornupgrSound");
    gFlameLampNode      = BlockContainer::FindBlockByName(nullptr, "flame_lamp");
    gFlameSpaceNode     = BlockContainer::FindBlockByName(nullptr, "FlameSpace");
    gEffectHLReflection = NamedResourceStorage::GetByName("effect_HLReflection");
    gEffectSLReflection = NamedResourceStorage::GetByName("effect_SLReflection");
    gEffectBLReflection = NamedResourceStorage::GetByName("effect_BLReflection");
    gHlrKeyL            = BlockContainer::FindBlockByName(nullptr, "HLRKeyL");
    gHlrKeyR            = BlockContainer::FindBlockByName(nullptr, "HLRKeyR");
    gSlrKeyL            = BlockContainer::FindBlockByName(nullptr, "SLRKeyL");
    gSlrKeyR            = BlockContainer::FindBlockByName(nullptr, "SLRKeyR");
    gBlrKeyL            = BlockContainer::FindBlockByName(nullptr, "BLRKeyL");
    BlockBase* result   = BlockContainer::FindBlockByName(nullptr, "BLRKeyR");
    gBlrKeyR            = result;
    return result;
}

// 0x53FCA0 - вход игровой сессии
void InitGameSessionVehicles(TheGame* game, int32 netIdBase) {
    // Раздача сетевых id ветки движущихся предметов; аргумент - слово
    MovingItem::InitNetIds((int16)netIdBase);
    SetupSinTableAndOthers(game);
    gViewProvider = game;
    gCabChan->Init(game);
    InitVehicleNodes();
}

// 0x53FCF0 - выход сессии; хвост - CabChan::ResetSessionState. gCabChan не проверяется на null
void ShutdownGameSessionVehicles() {
    MovingItem::ResetRegistry();
    gVehicleListHead = nullptr;
    gDword6EF220     = 0;
    gCabChan->ResetSessionState();
}
