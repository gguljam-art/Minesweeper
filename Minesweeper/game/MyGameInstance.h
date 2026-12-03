#pragma once

#include "core/gameinstance/GameInstance.h"
#include "ui/Bord.h"

#include <string>
#include <vector>
#include <memory>

class Bord;

class MyGameInstance : public GameInstance {
private:
    MyGameInstance() = default;

public:
    std::string gameTitle = "MINESWEEPER";
    int WINDWHITH = 500;
    int WINDHIGHT = 500;
    int bordNum = 10;

    int FPS = 60;
    std::vector<std::shared_ptr<Bord>> buttons;

    static MyGameInstance& getGameinstance() {
        static MyGameInstance instance;
        return instance;
    }
};
