#pragma once

#include "Box.h"

class HorizontalBox : public Box {
public:
    HorizontalBox() = default;
    HorizontalBox(std::initializer_list<std::shared_ptr<Widget>> list)
        : Box(list) {
        updateLayout();
    }
    ~HorizontalBox() override = default;

    void updateLayout() override {
        float currentX = position.x + padding;
        float startY = position.y + padding;

        if (fillChildren && !children.empty() && size.x > 0.0f && size.y > 0.0f) {
            float availWidth = size.x - padding * 2.0f - spacing * (children.size() - 1);
            float availHeight = size.y - padding * 2.0f;
            float childWidth = availWidth / static_cast<float>(children.size());

            for (auto& child : children) {
                if (!child) continue;
                child->setWidgetSize(childWidth, availHeight);
                child->setWidgetPosition(currentX, startY);
                currentX += childWidth + spacing;
            }
            return;
        }

        float maxHeight = 0.0f;

        for (auto& child : children) {
            if (!child) continue;
            child->setWidgetPosition(currentX, startY);
            currentX += child->size.x + spacing;

            if (child->size.y > maxHeight) {
                maxHeight = child->size.y;
            }
        }

        float totalWidth = (currentX > position.x + padding)
            ? (currentX - (position.x + padding) - spacing)
            : 0.0f;

        size = { totalWidth + padding * 2.0f, maxHeight + padding * 2.0f };
    }
};
