#pragma once

class GameInstance {
public:
    GameInstance() = default;
    virtual ~GameInstance() = default;

    virtual void init() {}
    virtual void shutdown() {}

public:
    int windowWidth = 500;
    int windowHeight = 500;
    int fps = 60;
};
