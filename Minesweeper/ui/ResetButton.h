#pragma once

#include "core/hud/widget/Button.h"
#include <vector>
#include <string>

class ResetButton : public Button {
public:
	virtual void hover() override;
	virtual void buttonDown() override;
	virtual void buttonUp() override;

	void GameReset();
    bool isNum(int checkNum, int&& lengt);

	void setBordNum(vector<vector<string>>& inData, int indexX, int indexY);
};