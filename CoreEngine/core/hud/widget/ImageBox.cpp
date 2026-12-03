#include "ImageBox.h"

ImageBox::~ImageBox() {
    unload();
}

bool ImageBox::loadImage(const std::string& path) {
    unload();

    texture = LoadTexture(path.c_str());
    hasTexture = (texture.id != 0);

    if (hasTexture && size.x == 0.0f && size.y == 0.0f) {
        size = { (float)texture.width, (float)texture.height };
    }

    return hasTexture;
}

void ImageBox::unload() {
    if (hasTexture) {
        UnloadTexture(texture);
        texture = { 0 };
        hasTexture = false;
    }
}

void ImageBox::draw() {
    if (!isVisible || !hasTexture) return;

    Rectangle src = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };
    Rectangle dst = { position.x, position.y, size.x, size.y };
    DrawTexturePro(texture, src, dst, { 0.0f, 0.0f }, rotation, tint);
}

ImageBox& ImageBox::setPose(float x, float y) {
    position = { x, y };
    return *this;
}

ImageBox& ImageBox::setSize(float width, float height) {
    size = { width, height };
    return *this;
}

ImageBox& ImageBox::setTint(Color inTint) {
    tint = inTint;
    return *this;
}
