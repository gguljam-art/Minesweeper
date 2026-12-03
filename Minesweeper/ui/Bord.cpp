#include "Bord.h"
#include "game/MyGameInstance.h"
#include <string>

void Bord::bordOppen() {
    if (text == "*") {
        btnColor = RED;
        for (auto currntbutton : MyGameInstance::getGameinstance().buttons) {
            if (currntbutton->text == "*") {
                currntbutton->state = EBordState::open;
                currntbutton->btnColor = RED;
            }
        }
        return;
    }

    if (text != "0") return;

    neighbor([](auto& button) {
        if (button->text != "*" && button->state != EBordState::open && button->state != EBordState::flag) {
            button->state = EBordState::open;
            if (button->text == "0") button->bordOppen();
        }
        
    });
}

bool Bord::isHover(Vector2& mousePos) {
    bool isHovered = CheckCollisionPointRec(mousePos, rect);

    //mClick상태에서 마우스를 때었을 때 반응 설정

    bool leftDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    bool rightDown = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    bool leftReleased = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
    bool rightReleased = IsMouseButtonReleased(MOUSE_BUTTON_RIGHT);

    // 1. 마우스 입력 및 상태(state) 전환 처리
    if (isHovered) {
        if (leftDown && rightDown) {
            mBtnOpen(); // 주변 타일들을 sClick 상태로 만듦
            if (state == EBordState::normal) {
                state = EBordState::mClick;
            }
        }
        else if (leftDown) {
            if (state == EBordState::normal) {
                state = EBordState::lClick;
            }
        }
        else if (state == EBordState::lClick && leftReleased) {
            state = EBordState::open;
            bordOppen();
        }
        // 닫힌 타일 동시클릭 해제 시 원상복구
        else if (state == EBordState::mClick && (leftReleased || rightReleased)) {
            state = EBordState::normal;
        }
        else if (rightReleased && !leftDown) {
            if (state == EBordState::normal) {
                state = EBordState::flag;
            }
            else if (state == EBordState::flag) {
                state = EBordState::normal;
            }
            btnColor = NORMALCOLOR;
        }
    }
    else {
        if (state == EBordState::lClick || state == EBordState::mClick) {
            state = EBordState::normal;
        }
    }

    if (state == EBordState::sClick) {
        shared_ptr<Bord> centerBtn = nullptr;
        neighbor([&](shared_ptr<Bord>& b) {
            if (CheckCollisionPointRec(mousePos, b->rect)) {
                centerBtn = b;
            }
            });

        if (centerBtn != nullptr && (leftReleased || rightReleased)) {
            bool canOpen = false;

            // 중심 타일이 열린 숫자 타일일 때 주변 깃발 수 확인
            if (centerBtn->state == EBordState::open && centerBtn->text != "0" && centerBtn->text != "*") {
                int flagCount = 0;
                centerBtn->neighbor([&](shared_ptr<Bord>& nb) {
                    if (nb->state == EBordState::flag) {
                        flagCount++;
                    }
                    });

                if (flagCount == std::stoi(centerBtn->text)) {
                    canOpen = true;
                }
            }

            if (canOpen) {
                state = EBordState::open;
                bordOppen();
            }
            else {
                state = EBordState::normal;
            }
        }
        else if (centerBtn == nullptr || !(leftDown && rightDown)) {
            state = EBordState::normal;
        }
    }

    // 2. 최종 결정된 state에 따라 색상(btnColor) 적용
    if (state == EBordState::open) {
        btnColor = text != "*" ? Color{ 100, 110, 130, 255 } : RED;
    }
    else if (state == EBordState::flag) {
        btnColor = { 220, 140, 40, 255 };
    }
    else if (state == EBordState::lClick || state == EBordState::mClick || state == EBordState::sClick) {
        btnColor = CLICKCOLOR;
    }
    else if (state == EBordState::normal) {
        if (isHovered) {
            btnColor = HOVERCOLOR;
        }
        else {
            btnColor = { 60, 110, 180, 255 };
        }
    }

    return isHovered;
}

void Bord::neighbor(function< void(shared_ptr<Bord>& button) > action)
{
    if (state == EBordState::flag) return;
    auto& buttons = MyGameInstance::getGameinstance().buttons;
    int bordNum = MyGameInstance::getGameinstance().bordNum;

    int row = index >> 16;
    int col = index & 0xFFFF;

    //보드 유효성체크 람다함수
    auto isNum = [](int current, int length) -> bool {
        return current >= 0 && current < length;
        };

    for (int i = row - 1; i <= row + 1; i++) {
        if (!isNum(i, bordNum)) continue;
        for (int j = col - 1; j <= col + 1; j++) {
            if (!isNum(j, bordNum) || (i == row && j == col)) continue;

            int currntButtonIndex = (i * bordNum + j);
            action(buttons[currntButtonIndex]);
        }
    }
}

void Bord::mBtnOpen()
{
    neighbor([](auto& button) {
        if (button->state != EBordState::open && button->state != EBordState::flag)
        {
            button->btnColor = button->CLICKCOLOR;
            button->state = EBordState::sClick;
        }
        });
}