#pragma once

#include "raylib.h"

class Actor {
public:
    Actor() = default;
    virtual ~Actor() = default;

    // 액터가 월드에 스폰될 때 호출
    virtual void beginPlay() {}

    // 매 프레임 상태 업데이트
    virtual void tick(float deltaTime) {
        (void)deltaTime;
    }

    // 매 프레임 렌더링
    virtual void draw() {}

public:
    Vector2 position = { 0.0f, 0.0f };
    Vector2 size = { 0.0f, 0.0f };
    float rotation = 0.0f;

    bool isActive = true;
    bool isVisible = true;

    // 렌더링 순서 (숫자가 클수록 위에 그려짐)
    int layer = 0;
};
