#pragma once
#include "game/core/ScreenElement.h"

class SpriteContainer;

class ScreenSprite : public ScreenElement {
protected:
    SpriteContainer* mParent {};
    // Привязывать единственного ребёнка mParent к краям при смене размера;
    // писателя нет, привязка не включается
    int32 mAnchorSingleChild {};

public:
    ScreenSprite(ScreenElement* src, Rect rect);
    ~ScreenSprite() override;

    void InitGraphicsData(int width, int height, int depth, int flags) override;
    void Update() override;
    void Render() override;
    int ProcessEvents(void* controllerData) override;
};
