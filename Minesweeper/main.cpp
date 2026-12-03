#include "raylib.h"
#include "game/MyGameInstance.h"
#include "core/frame/Frame.h"
#include "core/world/GameWorld.h"
#include "game/TitleHUD.h"
#include "ui/Bord.h"
#include "ui/ResetButton.h"

#include <vector>
#include <iostream>
#include <string>
#include <thread>

using namespace std;

void testThread(bool& run) {
    int testint = 0;
    while (run) {
        cout << "testThread: " << testint << endl;
        this_thread::sleep_for(chrono::seconds(1));
        testint++;
    }
}

int main() {
    int bordNum = MyGameInstance::getGameinstance().bordNum;
    // 1. 프레임 생성 (창 초기화)
    Frame frame(
        MyGameInstance::getGameinstance().WINDWHITH,
        MyGameInstance::getGameinstance().WINDHIGHT + 100,
        MyGameInstance::getGameinstance().gameTitle.c_str(),
        MyGameInstance::getGameinstance().FPS
    );

    // 2. 월드 및 타이틀 HUD 생성 후 프레임에 등록
    shared_ptr<GameWorld> world = make_shared<GameWorld>();
    shared_ptr<TitleHUD> hud = make_shared<TitleHUD>();
    frame.setWorld(world);
    frame.setHUD(hud);

    // 쓰레드 테스트
    bool run = true;
    thread teset(testThread, ref(run));

    // 3. 메인 루프 실행
    frame.run();

    if(teset.joinable()) {
        run = false;
        teset.join();
	}

    return 0;
}