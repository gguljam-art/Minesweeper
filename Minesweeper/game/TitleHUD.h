#pragma once

#include "core/hud/HUD.h"
#include "game/TitleWidget.h"

class TitleHUD : public HUD {
public:
    void beginPlay() override {
        addWidget(WNew<TitleWidget>());
    }
};
