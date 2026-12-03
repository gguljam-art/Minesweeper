#pragma once

#include "raylib.h"
#include "Widget.h"
#include <string>

class ImageBox : public Widget {
public:
    ImageBox() = default;
    ~ImageBox() override;

    bool loadImage(const std::string& path);
    void unload();

    void draw() override;

    ImageBox& setPose(float x, float y);
    ImageBox& setSize(float width, float height);
    ImageBox& setTint(Color inTint);

public:
    Texture2D texture = { 0 };
    bool hasTexture = false;
    Color tint = WHITE;
};
