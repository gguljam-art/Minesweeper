#include "game/MyHUD.h"
#include "game/MyGameInstance.h"
#include "game/TitleHUD.h"
#include "ui/Bord.h"

void MyHUD::beginPlay() {
    // 게임 화면 크기 계산 (하단 보드 + 상단 리셋 버튼 영역 100px)
    float winW = static_cast<float>(MyGameInstance::getGameinstance().WINDWHITH);
    float winH = static_cast<float>(MyGameInstance::getGameinstance().WINDHIGHT + 100);

    // 상단 리셋 버튼 생성 및 초기 보드 세팅
    resetButton = WNew<ResetButton>();
    resetButton->set().setSize(150, 50).setText("reset");
    resetButton->GameReset();

    // 리셋 버튼을 상단 중앙에 배치
    auto root = WNew<VerticalBox>{
        resetButton
    };
    root->setWidgetPosition((winW / 2.0f) - (resetButton->rect.width / 2.0f), 0.0f);
    addWidget(root);

    // ESC 일시정지 메뉴 구성 (Restart / Main Menu / Exit)
    pauseMenu = WNew<VerticalBox>{
        WNew<MenuButton>("Restart", 180.0f, 50.0f)
            .onClick([this]() {
                if (resetButton) {
                    resetButton->GameReset();
                }
                setPaused(false);
            }),
        WNew<MenuButton>("Main Menu", 180.0f, 50.0f)
            .onClick([this]() {
                if (ownerFrame) {
                    ownerFrame->setHUD(std::make_shared<TitleHUD>());
                }
            }),
        WNew<MenuButton>("Exit", 180.0f, 50.0f)
            .onClick([this]() {
                if (ownerFrame) {
                    ownerFrame->quit();
                }
            })
    };
    pauseMenu->fillChildren = false;
    pauseMenu->spacing = 15.0f;
    pauseMenu->setWidgetPosition((winW - 180.0f) / 2.0f, (winH - 180.0f) / 2.0f);
    setPaused(false); // 시작 시에는 일시정지 메뉴 숨김

    addWidget(pauseMenu);
}

void MyHUD::setPaused(bool paused) {
    isPaused = paused;
    if (pauseMenu) {
        pauseMenu->isVisible = isPaused;
        pauseMenu->isActive = isPaused;
    }
}

void MyHUD::tick(float deltaTime) {
    // ESC 키로 일시정지 토글
    if (IsKeyPressed(KEY_ESCAPE)) {
        setPaused(!isPaused);
    }

    // 일시정지 중에는 일시정지 메뉴만 입력 처리하고 아래 보드 입력은 차단
    if (isPaused) {
        if (pauseMenu && pauseMenu->isActive) {
            pauseMenu->tick(deltaTime);
        }
        return;
    }

    HUD::tick(deltaTime);

    // 보드 버튼들의 마우스 호버/클릭 상태 업데이트
    Vector2 mousePos = GetMousePosition();
    auto& buttons = MyGameInstance::getGameinstance().buttons;
    for (auto& button : buttons) {
        button->isHover(mousePos);
    }
}

void MyHUD::draw() {
    // 보드 버튼 렌더링
    const auto& buttons = MyGameInstance::getGameinstance().buttons;
    for (const auto& button : buttons) {
        button->setDraw();
    }

    // 일시정지 중에는 반투명 어두운 배경 오버레이 표시
    if (isPaused) {
        DrawRectangle(
            0, 0,
            MyGameInstance::getGameinstance().WINDWHITH,
            MyGameInstance::getGameinstance().WINDHIGHT + 100,
            { 0, 0, 0, 160 }
        );
    }

    // 상단 리셋 버튼 및 (활성 시) 일시정지 메뉴 렌더링
    HUD::draw();
}
