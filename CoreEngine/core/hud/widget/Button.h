#pragma once
#include "raylib.h"
#include "Widget.h"
#include <string>
#include <iostream>

using namespace std;

enum class EBtnState {
	normal, hover, down, click
};

class Button : public Widget {
private:
	const Color NORMAL = { 100,100,100,255 };
	const Color HOVER = { 80,80,80,255 };
	const Color LINE = { 30,30,30,255 };
	const Color HOVERLINE = { 30,30,30,255 };

	EBtnState state = EBtnState::normal;

public:
	Button();
	Button(float x, float y, float width, float height) {
		rect = { x, y, width, height };
		position = { x, y };
		size = { width, height };
	}
	
	Rectangle rect;
	Color btnColor = {100,100,100,255};
	Color lineColor = { 0,0,0,255 };
	Color textColor = { 255,255,255,255 };
	string text;
	int fontsize;
	int textX;
	int textY;

	virtual void hover();
	virtual void buttonDown();
	virtual void buttonUp();

	void isHoverd(Vector2& mousePos);
	void setDraw();

	void tick(float deltaTime) override {
		(void)deltaTime;
		Vector2 mousePos = GetMousePosition();
		isHoverd(mousePos);
	}

	void draw() override {
		setDraw();
	}

	void setWidgetSize(float width, float height) override {
		rect.width = width;
		rect.height = height;
		Widget::setWidgetSize(width, height);
		setTextpos();
	}

	void setWidgetPosition(float x, float y) override {
		rect.x = x;
		rect.y = y;
		Widget::setWidgetPosition(x, y);
		setTextpos();
	}

	//rect : raylib의 사각형 구조체, position : 버튼의 위치, size : 버튼의 크기
	Button& setSize(float width, float height) {
		rect.width = width;
		rect.height = height;
		size = { width, height };
		return *this;
	};
	Button& setPose(float x, float y) {
		rect.x = x;
		rect.y = y;
		position = { x, y };
		return *this;
	};
	Button& set() {
		return *this;
	};
	Button& setColor(Color& inColor) {
		btnColor = inColor;
		return *this;
	};
	Button& setColor(Color& inColor, Color& inLineColor) {
		btnColor = inColor;
		lineColor = inLineColor;
		return *this;
	};
	Button& setLineColor(Color& inColor) {
		lineColor = inColor;
		return *this;
	};
	Button& setText(string&& inText) {
		text = inText;
		setTextpos();
		return *this;
	}
	Button& setText(string& inText, Color& inColor) {
		text = inText;
		textColor = inColor;
		setTextpos();
		return *this;
	}
	Button& setText(string& inText, float inFontSize) {
		text = inText;
		fontsize = inFontSize;
		setTextpos();
		return *this;
	}
	Button& setText(string& inText, float inFontSize, Color& inColor) {
		text = inText;
		fontsize = inFontSize;
		textColor = inColor;
		setTextpos();
		return *this;
	}
	Button& setTextColor(Color& inColor) {
		textColor = inColor;
		return *this;
	}
private:
	// 텍스트 위치 설정
	void setTextpos();
};
