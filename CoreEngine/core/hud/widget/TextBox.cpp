#include "TextBox.h"

TextBox::TextBox(float x, float y, const std::string& text, int fontSize, Color textColor)
    : text(text), fontSize(fontSize), textColor(textColor) {
    position = { x, y };
}

void TextBox::draw() {
    if (!isVisible) return;

    if (bgColor.a > 0) {
        DrawRectangle((int)position.x, (int)position.y, (int)size.x, (int)size.y, bgColor);
    }

    if (!text.empty()) {
        int textW = MeasureText(text.c_str(), fontSize);
        float drawX = position.x;

        if (align == ETextAlign::Center) {
            drawX = (size.x > 0.0f)
                ? position.x + (size.x - textW) / 2.0f
                : position.x - textW / 2.0f;
        } else if (align == ETextAlign::Right) {
            drawX = (size.x > 0.0f)
                ? position.x + size.x - textW
                : position.x - textW;
        }

        float drawY = (size.y > 0.0f)
            ? position.y + (size.y - fontSize) / 2.0f
            : position.y;

        DrawText(text.c_str(), (int)drawX, (int)drawY, fontSize, textColor);
    }
}

TextBox& TextBox::setPose(float x, float y) {
    position = { x, y };
    return *this;
}

TextBox& TextBox::setSize(float width, float height) {
    size = { width, height };
    return *this;
}

TextBox& TextBox::setText(const std::string& inText) {
    text = inText;
    return *this;
}

TextBox& TextBox::setFontSize(int inFontSize) {
    fontSize = inFontSize;
    return *this;
}

TextBox& TextBox::setTextColor(Color inColor) {
    textColor = inColor;
    return *this;
}

TextBox& TextBox::setBgColor(Color inColor) {
    bgColor = inColor;
    return *this;
}

TextBox& TextBox::setAlign(ETextAlign inAlign) {
    align = inAlign;
    return *this;
}

TextBox& TextBox::center() {
    align = ETextAlign::Center;
    return *this;
}
