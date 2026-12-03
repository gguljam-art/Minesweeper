# rayGame (MINESWEEPER)

C++와 **raylib**를 기반으로 언리얼 엔진의 구조를 참고하여 제작 중인 게임 프로젝트입니다.

## Core 구조 (`Project1/core/`)

- **`core/frame/Frame`**
  - 윈도우 생성/종료 및 메인 루프(`run()`) 담당
  - `GameWorld`와 `HUD`를 분리하여 `beginPlay()`, `tick(deltaTime)`, `draw()` 순회 실행
  - 루프 실행 중 안전한 HUD 전환(`pendingHUD`) 및 `quit()` 지원
- **`core/world/GameWorld`**
  - 월드에 배치되는 `Actor`들의 생명주기 관리 (`spawnActor<T>()`, `beginPlay()`, `tick()`, `draw()`)
- **`core/actor/Actor`**
  - 월드 오브젝트 기본 클래스 (`position`, `size`, `rotation`, `isActive`, `isVisible`, `layer`)
- **`core/hud/HUD`**
  - UI 위젯 관리(`addWidget()`) 및 월드 위에 렌더링되는 HUD 계층
- **`core/hud/widget/`**
  - `Widget`: UI 전용 최상위 클래스 및 `WNew<T>` 선언형 생성 헬퍼
  - `Box`, `VerticalBox`, `HorizontalBox`: 자식 위젯 자동 배치 및 크기 분배(`fillChildren`) 컨테이너
  - `Button`, `TextBox`, `ImageBox`: 기본 UI 위젯
- **`core/gameinstance/GameInstance`**
  - 게임 전역 설정 및 유지 데이터를 위한 엔진 기본 클래스

## Game 구현 (`Project1/game/`, `Project1/ui/`)

- **`MyGameInstance`**: 게임 제목(`gameTitle`), 창 크기, FPS, 보드 데이터 등 게임 전용 전역 상태
- **`TitleHUD`**: 타이틀 화면 (`Start`, `Settings`, `Exit`)
- **`MyHUD`**: 인게임 화면, `ResetButton`, `ESC` 일시정지 메뉴 (`Restart`, `Main Menu`, `Exit`)
- **`Bord` / `ResetButton`**: 지뢰찾기 보드 및 리셋 기능
