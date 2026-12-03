#pragma once

#include "Box.h"

class VerticalBox : public Box {
public:
    VerticalBox() = default;
    VerticalBox(std::initializer_list<std::shared_ptr<Widget>> list)
        : Box(list) {
        updateLayout();
    }
    ~VerticalBox() override = default;

    void updateLayout() override {
        float currentY = position.y + padding;
        float startX = position.x + padding;

        if (fillChildren && !children.empty() && size.x > 0.0f && size.y > 0.0f) {
            float availWidth = size.x - padding * 2.0f;
            float availHeight = size.y - padding * 2.0f - spacing * (children.size() - 1);
            float childHeight = availHeight / static_cast<float>(children.size());

            for (auto& child : children) {
                if (!child) continue;
                child->setWidgetSize(availWidth, childHeight);
                child->setWidgetPosition(startX, currentY);
                currentY += childHeight + spacing;
            }
            return;
        }

        float maxWidth = 0.0f;

        for (auto& child : children) {
            if (!child) continue;
            child->setWidgetPosition(startX, currentY);
            currentY += child->size.y + spacing;

            if (child->size.x > maxWidth) {
                maxWidth = child->size.x;
            }
        }

        float totalHeight = (currentY > position.y + padding)
            ? (currentY - (position.y + padding) - spacing)
            : 0.0f;

        size = { maxWidth + padding * 2.0f, totalHeight + padding * 2.0f };
    }
};
