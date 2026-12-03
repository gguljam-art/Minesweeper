#include "ResetButton.h"
#include "game/MyGameInstance.h"
#include "core/hud/widget/VerticalBox.h"
#include "core/hud/widget/HorizontalBox.h"

void ResetButton::hover()
{
	Button::hover();
}

void ResetButton::buttonDown()
{
	Button::buttonDown();
}

void ResetButton::buttonUp()
{
	Button::buttonUp();
	GameReset();
}

void ResetButton::GameReset()
{
    int bordNum = MyGameInstance::getGameinstance().bordNum;

    vector<vector<string>> data(bordNum, vector<string>(bordNum, "0"));

    int mineCount = 20;
    if (mineCount >= bordNum * bordNum) mineCount = (bordNum * bordNum) / 3;

    int placedMines = 0;
    while (placedMines < mineCount) {
        int randNum01 = GetRandomValue(0, bordNum - 1);
        int randNum02 = GetRandomValue(0, bordNum - 1);
        if (data[randNum01][randNum02] != "*") {
            data[randNum01][randNum02] = "*";
            setBordNum(data, randNum01, randNum02);
            placedMines++;
        }
    }

    vector<shared_ptr<Bord>> newButtons;
    auto boardBox = WNew<VerticalBox>();

    for (int i = 0; i < data.size(); i++) {
        auto row = WNew<HorizontalBox>();
        int j = 0;
        for (string& str : data[i]) {
            shared_ptr<Bord> button = WNew<Bord>(0.0f, 0.0f, 0.0f, 0.0f, str.c_str());
            button->index = (i << 16) | j;
            row->addChild(button);
            newButtons.push_back(button);
            j++;
        }
        boardBox->addChild(row);
    }

    boardBox->setWidgetSize(
        (float)MyGameInstance::getGameinstance().WINDWHITH,
        (float)MyGameInstance::getGameinstance().WINDHIGHT
    );
    boardBox->setWidgetPosition(0.0f, 100.0f);

    MyGameInstance::getGameinstance().buttons = newButtons;
    int test = MyGameInstance::getGameinstance().buttons.size();
    cout << test << endl;
}

bool ResetButton::isNum(int checkNum, int&& lengt)
{
    {
        if (checkNum < 0 || checkNum >= lengt) {
            return false;
        }
        return true;
    }
    return false;
}

void ResetButton::setBordNum(vector<vector<string>>& inData, int indexX, int indexY)
{
    for (int i = indexX - 1; i <= indexX + 1; i++) {
        for (int j = indexY - 1; j <= indexY + 1; j++) {
            if (isNum(i, inData.size()) && isNum(j, inData.size())) {
                if (inData[i][j] != "*") {
                    inData[i][j] = to_string(stoi(inData[i][j]) + 1);
                }
            }
        }
    }
}
