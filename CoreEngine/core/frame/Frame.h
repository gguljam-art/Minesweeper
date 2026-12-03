#pragma once

#include "raylib.h"
#include "core/world/GameWorld.h"
#include "core/hud/HUD.h"
#include <functional>
#include <memory>
#include <vector>

class HUD;

class Frame {
public:
    Frame(int width, int height, const char* title, int fps = 60);
    ~Frame();

    // 실행할 월드 설정
    void setWorld(std::shared_ptr<GameWorld> newWorld);

    // 실행할 HUD 설정
    void setHUD(std::shared_ptr<HUD> newHUD);

    // 메인 루프 실행
    void run();

    // 프로그램 종료 요청
    void quit() { shouldClose = true; }

private:
    int width;
    int height;
    const char* title;
    int fps;
    bool initialized = false;
    bool isRunning = false;
    bool shouldClose = false;
    std::shared_ptr<GameWorld> world;
    std::shared_ptr<HUD> hud;
    std::vector<std::function<void()>> pendingActions;
};
