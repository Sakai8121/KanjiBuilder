#include "Core/GameEngine.h"
#include "Core/EventBus.h"
#include <Dxlib.h>
#include <algorithm>
#include "Core/Logger.h"
#include "Core/Time.h"
#include "Core/InputManager.h"

GameEngine::GameEngine(std::unique_ptr<Scene> firstScene)
{
    InputManager::GetInstance().Init(); // シーンより先に初期化
    SceneManager::GetInstance().Init(std::move(firstScene));
}

void GameEngine::Loop()
{
    while (ProcessMessage() == 0) {
		Time::GetInstance().Update();
        InputManager::GetInstance().Update(); // シーン更新より前
        ClearDrawScreen();

        // --- ゲーム更新・描画処理 ---
        SceneManager::GetInstance().Update(Time::GetInstance().GetDeltaTime());
        EventBus::GetInstance().Flush(); // シーンの更新が終わってから
        SceneManager::GetInstance().ProcessGC(); // Update内でGameObjectの破棄は行わない。ProcessGCで遅延破棄する
        SceneManager::GetInstance().Draw(); // 新しい状態での描画

        ScreenFlip();

        // シーン操作の要求を実行する
        SceneManager::GetInstance().ApplyPendingAction();
    }
}