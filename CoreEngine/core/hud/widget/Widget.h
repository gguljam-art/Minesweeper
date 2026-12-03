#pragma once

#include "raylib.h"
#include <initializer_list>
#include <memory>
#include <utility>

class Frame;
class Widget;

struct Sloat {
    std::shared_ptr<Widget> child;
    float padding = 0.0f;

    Sloat& operator[](std::shared_ptr<Widget> inChild) {
        child = std::move(inChild);
        return *this;
    }
};

class Widget {
public:
    Widget() = default;
    virtual ~Widget() = default;

    // 매 프레임 상태 업데이트
    virtual void tick(float deltaTime) {
        (void)deltaTime;
    }

    // 매 프레임 렌더링
    virtual void draw() {}

    // 위치/크기 변경 시 자식 레이아웃 재계산용 훅
    virtual void setWidgetPosition(float x, float y) {
        position = { x, y };
        updateLayout();
    }

    virtual void setWidgetSize(float width, float height) {
        size = { width, height };
        updateLayout();
    }

    virtual void updateLayout() {}

public:
    Vector2 position = { 0.0f, 0.0f };
    Vector2 size = { 0.0f, 0.0f };
    float rotation = 0.0f;

    bool isActive = true;
    bool isVisible = true;
    float padding = 0.0f;
    Frame* ownerFrame = nullptr;

    static std::shared_ptr<Sloat> AddSloat() {
        return std::make_shared<Sloat>();
    }
};

template <typename T>
struct WNew {
    std::shared_ptr<T> ptr;

    WNew(std::initializer_list<std::shared_ptr<Widget>> list)
        : ptr(std::make_shared<T>(list)) {}

    template <typename... Args>
    WNew(Args&&... args)
        : ptr(std::make_shared<T>(std::forward<Args>(args)...)) {}

    template <typename Fn>
    WNew& onClick(Fn&& fn) {
        ptr->onClick = std::forward<Fn>(fn);
        return *this;
    }

    WNew& operator+(const std::shared_ptr<Sloat>& sloat) {
        if (sloat && sloat->child) {
            ptr->addChild(sloat->child);
        }
        return *this;
    }

    operator std::shared_ptr<T>() const { return ptr; }
    operator std::shared_ptr<Widget>() const { return ptr; }
    T* operator->() const { return ptr.get(); }
};
