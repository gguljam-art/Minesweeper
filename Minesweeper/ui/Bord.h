#pragma once

#include "raylib.h"
#include "core/hud/widget/Widget.h"
#include <vector>
#include <iostream>
#include <string>
#include <functional>

using namespace std;

class GameInstance;

enum class EBordState {
    normal, open, lClick, rClick, mClick, sClick, flag
};

class Bord : public Widget {
private:
    const Color NORMALCOLOR = { 60, 110, 180, 255 };
    const Color OPPENCOLOR = { 100, 110, 130, 255 };
    const Color CLICKCOLOR = { 20, 70, 140, 255 };
    const Color HOVERCOLOR = { 35,80,137,255 };
public:
    void bordOppen();
    ///x, y, 너비, 높이
    Bord(float x, float y, float width, float height, const string& setText) {
        rect = { x, y, width, height };
        text = setText;
    }
    int index;

    Rectangle rect;
    Color btnColor;
    Color borderColor = WHITE;
    string text;
    EBordState state = EBordState::normal;

    void setWidgetSize(float width, float height) override {
        rect.width = width;
        rect.height = height;
        Widget::setWidgetSize(width, height);
    }

    void setWidgetPosition(float x, float y) override {
        rect.x = x;
        rect.y = y;
        Widget::setWidgetPosition(x, y);
    }

    bool isHover(Vector2& mousePos);

    void setDraw() const {
        //DrawRectangleRec(rect, btnColor);
        //사각형영역, 둥근정도, 곡선, 해상도, 선두께, 선색상;
        DrawRectangleRounded(rect, 0.1f, 15, btnColor);
        DrawRectangleRoundedLinesEx(rect, 0.1f, 15, 2.f, borderColor);

        //보드 오픈 처리
        if (state == EBordState::open) {
            int fontsize = 20;
            int textX = rect.x + ((rect.width - MeasureText(text.c_str(), fontsize)) / 2);
            int textY = rect.y + ((rect.height - fontsize) / 2);
            DrawText(text.c_str(), textX, textY, fontsize, WHITE);
        }
        //깃발 || 물음표 상태 처리
        else if (state == EBordState::flag) {
            string subtext = "flag" ;
            int fontsize = 20;
            int textX = rect.x + ((rect.width - MeasureText(subtext.c_str(), fontsize)) / 2);
            int textY = rect.y + ((rect.height - fontsize) / 2);
            DrawText(subtext.c_str(), textX, textY, fontsize, WHITE);
        }

    }

    void neighbor( function< void( shared_ptr<Bord>& button) > action );
    void mBtnOpen();
};