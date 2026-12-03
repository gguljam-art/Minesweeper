#include "Button.h"

#include <iostream>

Button::Button()
{
	//기본설정
	text = "";
	fontsize = 20;
	setTextpos();
}

void Button::hover()
{

}

void Button::buttonDown()
{
	cout << "buttondowun" << endl;
}

void Button::buttonUp()
{
	cout << "click" << endl;
}

void Button::isHoverd(Vector2& mousePos)
{
	bool isHovered = CheckCollisionPointRec(mousePos, rect);
	bool isButtonDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
	bool isButtonUp = IsMouseButtonUp(MOUSE_BUTTON_LEFT);

	if (isHovered && isButtonDown) {
		state = EBtnState::down;
	}
	else if (state == EBtnState::down && isHovered && isButtonUp) {
		state = EBtnState::click;
	}
	else if (isHovered) {
		state = EBtnState::hover;
	}
	else {
		state = EBtnState::normal;
	}

	if (state == EBtnState::normal) {
		btnColor = NORMAL;
		lineColor = LINE;
	}
	else if (state == EBtnState::hover) {
		btnColor = HOVER;
		lineColor = HOVERLINE;
		hover();
	}
	else if (state == EBtnState::down) {
		buttonDown();
	}
	else if (state == EBtnState::click) {
		buttonUp();
	}
}

void Button::setDraw()
{
	DrawRectangleRounded(rect, 0, 15, btnColor);
	//사각형영역, 둥근정도, 곡선, 해상도, 선두께, 선색상;
	DrawRectangleRoundedLinesEx(rect,0,15,2,lineColor);

	if(!text.empty() && text != ""){
		DrawText(text.c_str(), textX, textY, fontsize, textColor);
	}
}

void Button::setTextpos()
{
	textX = rect.x + ((rect.width - MeasureText(text.c_str(), fontsize)) / 2);
	textY = rect.y + ((rect.height - fontsize) / 2);
}
