#pragma once

#include "core/frame/Frame.h"
#include "core/hud/widget/Box.h"
#include "core/hud/widget/Button.h"
#include "core/hud/widget/TextBox.h"
#include "core/hud/widget/VerticalBox.h"
#include "game/MyGameInstance.h"
#include "game/MyHUD.h"

#include <functional>
#include <iostream>
#include <string>

class MenuButton : public Button {
public:
    MenuButton() = default;
    MenuButton(std::string inText, float width, float height, std::function<void()> inOnClick = nullptr)
        : onClick(std::move(inOnClick)) {
        set().setSize(width, height).setText(std::move(inText));
    }

    std::function<void()> onClick;

    void buttonUp() override {
        Button::buttonUp();
        if (onClick) {
            onClick();
        }
    }
};

class TitleWidget : public Box {
public:
    TitleWidget() {
        float winW = static_cast<float>(MyGameInstance::getGameinstance().WINDWHITH);
        const std::string& gameTitle = MyGameInstance::getGameinstance().gameTitle;

        auto titleText = WNew<TextBox>(0.0f, 100.0f, gameTitle, 40, WHITE);
        titleText->setSize(winW, 50.0f).center();
        addChild(titleText);

        auto menuBox = WNew<VerticalBox>{
            WNew<MenuButton>("Start", 180.0f, 50.0f)
                .onClick([this]() {
                    if (ownerFrame) {
                        ownerFrame->setHUD(std::make_shared<MyHUD>());
                    }
                }),
            WNew<MenuButton>("Settings", 180.0f, 50.0f)
                .onClick([]() {
                    std::cout << "Settings clicked" << std::endl;
                }),
            WNew<MenuButton>("Exit", 180.0f, 50.0f)
                .onClick([this]() {
                    if (ownerFrame) {
                        ownerFrame->quit();
                    }
                })
        };
        menuBox->fillChildren = false;
        menuBox->spacing = 15.0f;
        menuBox->setWidgetPosition((winW - 180.0f) / 2.0f, 220.0f);
        addChild(menuBox);
    }
};
