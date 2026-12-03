#pragma once

#include "core/hud/widget/Widget.h"
#include <vector>
#include <memory>
#include <utility>

class Frame;

class HUD {
public:
    HUD() = default;
    virtual ~HUD() = default;

    // 이미 생성된 위젯 추가
    void addWidget(std::shared_ptr<Widget> widget) {
        if (!widget) return;
        widget->ownerFrame = ownerFrame;
        widgets.push_back(widget);
    }

    // 위젯 생성과 동시에 추가
    template <typename T, typename... Args>
    std::shared_ptr<T> addWidget(Args&&... args) {
        auto widget = std::make_shared<T>(std::forward<Args>(args)...);
        widget->ownerFrame = ownerFrame;
        widgets.push_back(widget);
        return widget;
    }

    // UI 위젯 트리 구성 (Slate의 Construct 역할)
    virtual std::shared_ptr<Widget> child() { return nullptr; }

    // HUD 시작 시 게임/상태 초기화
    virtual void beginPlay() {}

    // 매 프레임 UI 상태 업데이트
    virtual void tick(float deltaTime) {
        for (auto& widget : widgets) {
            if (widget && widget->isActive) {
                widget->tick(deltaTime);
            }
        }
    }

    // 매 프레임 UI 렌더링 (월드 위에 그려짐)
    virtual void draw() {
        for (auto& widget : widgets) {
            if (widget && widget->isVisible) {
                widget->draw();
            }
        }
    }

public:
    Frame* ownerFrame = nullptr;

protected:
    std::vector<std::shared_ptr<Widget>> widgets;
};
