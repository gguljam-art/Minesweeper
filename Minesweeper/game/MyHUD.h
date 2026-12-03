#pragma once

#include "core/frame/Frame.h"
#include "core/hud/HUD.h"
#include "core/hud/widget/VerticalBox.h"
#include "ui/ResetButton.h"

#include <memory>

// 인게임 HUD (리셋 버튼, 보드 UI, ESC 일시정지 메뉴 관리)
class MyHUD : public HUD {
public:
    MyHUD() = default;

    // HUD 시작 시 위젯 생성 및 초기 배치
    void beginPlay() override;

    // 매 프레임 입력 및 위젯 상태 업데이트
    void tick(float deltaTime) override;

    // 매 프레임 보드 및 HUD 위젯 렌더링
    void draw() override;

private:
    // 일시정지 상태 전환 및 일시정지 메뉴 활성/표시 제어
    void setPaused(bool paused);

    std::shared_ptr<ResetButton> resetButton; // 상단 게임 리셋 버튼
    std::shared_ptr<VerticalBox> pauseMenu;   // ESC 일시정지 메뉴 컨테이너
    bool isPaused = false;                    // 현재 일시정지 여부
};
