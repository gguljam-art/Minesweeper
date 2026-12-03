#include "GameWorld.h"

void GameWorld::beginPlay() {
}

void GameWorld::tick(float deltaTime) {
    for (auto& actor : actors) {
        if (actor && actor->isActive) {
            actor->tick(deltaTime);
        }
    }
}

void GameWorld::draw() {
    for (const auto& actor : actors) {
        if (actor && actor->isVisible) {
            actor->draw();
        }
    }
}
