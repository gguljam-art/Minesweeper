#pragma once

#include "Widget.h"
#include <vector>
#include <memory>

class Box : public Widget {
public:
    Box() = default;
    Box(std::initializer_list<std::shared_ptr<Widget>> list) {
        for (const auto& child : list) {
            if (child) children.push_back(child);
        }
    }
    ~Box() override = default;

    void addChild(std::shared_ptr<Widget> child) {
        if (!child) return;
        children.push_back(child);
        updateLayout();
    }

    void tick(float deltaTime) override {
        if (!isActive) return;
        for (auto& child : children) {
            if (child && child->isActive) {
                child->tick(deltaTime);
            }
        }
    }

    void draw() override {
        if (!isVisible) return;
        for (auto& child : children) {
            if (child && child->isVisible) {
                child->draw();
            }
        }
    }

public:
    std::vector<std::shared_ptr<Widget>> children;
    float spacing = 0.0f;
    bool fillChildren = true;
};
