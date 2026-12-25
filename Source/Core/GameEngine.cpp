#include "Core/GameEngine.h"
#include <Dxlib.h>
#include <algorithm>
#include "Core/Logger.h"
#include "Core/Time.h"
#include "Core/InputManager.h"

GameEngine::GameEngine(std::unique_ptr<Scene> firstScene)
{
    _inputManager.Init(); // シーンより先に初期化
    _sceneManager.Init(_context, std::move(firstScene));
}

void GameEngine::Loop()
{
    while (ProcessMessage() == 0) {
		_time.Update();
        _inputManager.Update(); // シーン更新より前
        ClearDrawScreen();

        // --- ゲーム更新・描画処理 ---
        _sceneManager.Update(_time.GetUnscaledDeltaTime());
        _sceneManager.ProcessGC(); // Update内でGameObjectの破棄は行わない。ProcessGCで遅延破棄する
        _sceneManager.Draw(); // 新しい状態での描画

        ScreenFlip();

        // シーン操作の要求をまとめて実行する
        _sceneManager.ApplyPendingAction();
    }
}