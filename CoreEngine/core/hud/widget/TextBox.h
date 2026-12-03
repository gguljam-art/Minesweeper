#pragma once

#include "raylib.h"
#include "Widget.h"
#include <string>

enum class ETextAlign {
    Left,
    Center,
    Right
};

class TextBox : public Widget {
public:
    TextBox() = default;
    TextBox(float x, float y, const std::string& text, int fontSize = 20, Color textColor = WHITE);

    void draw() override;

    TextBox& setPose(float x, float y);
    TextBox& setSize(float width, float height);
    TextBox& setText(const std::string& inText);
    TextBox& setFontSize(int inFontSize);
    TextBox& setTextColor(Color inColor);
    TextBox& setBgColor(Color inColor);
    TextBox& setAlign(ETextAlign inAlign);
    TextBox& center();

public:
    std::string text;
    int fontSize = 20;
    Color textColor = WHITE;
    Color bgColor = { 0, 0, 0, 0 };
    ETextAlign align = ETextAlign::Left;
};
