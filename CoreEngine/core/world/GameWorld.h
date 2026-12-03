#pragma once

#include "raylib.h"
#include "core/actor/Actor.h"
#include <vector>
#include <memory>
#include <utility>

class ResetButton;

class GameWorld {
public:
    GameWorld() = default;
    ~GameWorld() = default;

    // 월드에 액터 스폰
    template <typename T, typename... Args>
    std::shared_ptr<T> spawnActor(Args&&... args) {
        auto actor = std::make_shared<T>(std::forward<Args>(args)...);
        actor->beginPlay();
        actors.push_back(actor);
        return actor;
    }

    // 월드 시작 시 초기화
    virtual void beginPlay();

    // 매 프레임 상태 업데이트
    virtual void tick(float deltaTime);

    // 매 프레임 렌더링
    virtual void draw();

protected:
    std::vector<std::shared_ptr<Actor>> actors;

private:
    std::shared_ptr<ResetButton> resetButton;
};
