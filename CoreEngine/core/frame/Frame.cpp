#include "Frame.h"

Frame::Frame(int width, int height, const char* title, int fps)
    : width(width), height(height), title(title), fps(fps) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(this->width, this->height, this->title);
    SetExitKey(KEY_NULL);
    SetTargetFPS(this->fps);
    initialized = true;
}

Frame::~Frame() {
    if (initialized) {
        CloseWindow();
        initialized = false;
    }
}

void Frame::setWorld(std::shared_ptr<GameWorld> newWorld) {
    world = newWorld;
}

void Frame::setHUD(std::shared_ptr<HUD> newHUD) {
    auto applyHUD = [this, newHUD]() {
        hud = newHUD;
        if (hud) {
            hud->ownerFrame = this;
            if (auto root = hud->child()) {
                hud->addWidget(root);
            }
            hud->beginPlay();
        }
    };

    if (isRunning) {
        pendingActions.push_back(std::move(applyHUD));
        return;
    }

    applyHUD();
}

void Frame::run() {
    isRunning = true;

    if (world) {
        world->beginPlay();
    }

    while (!WindowShouldClose() && !shouldClose) {
        // 1. 프레임 경과 시간 및 월드 / HUD 업데이트
        float deltaTime = GetFrameTime();
        if (world) {
            world->tick(deltaTime);
        }
        if (hud) {
            hud->tick(deltaTime);
        }

        // 2. 그리기 (월드 먼저, HUD를 그 위에)
        BeginDrawing();
            ClearBackground(BLACK);
            if (world) {
                world->draw();
            }
            if (hud) {
                hud->draw();
            }
        EndDrawing();

        // 3. 프레임 종료 후 대기 중인 작업 실행
        if (!pendingActions.empty()) {
            auto actions = std::move(pendingActions);
            pendingActions.clear();
            for (auto& action : actions) {
                if (action) {
                    action();
                }
            }
        }
    }

    isRunning = false;
}
