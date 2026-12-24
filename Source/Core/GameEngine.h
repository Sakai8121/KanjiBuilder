#pragma once
#include <vector>
#include <memory>
#include "Core/GameObject.h"
#include "Core/SceneManager.h"
#include "Core/InputManager.h"
#include "Core/Time.h"
#include "Core/EngineContext.h"
#include "Core/EventBus.h"

class GameEngine
{
public:
	GameEngine(std::unique_ptr<Scene> firstScene);
	void Loop();

private:
	// 【宣言順を変えないこと】
	// メンバーは宣言順に構築され、逆順に破棄される。
	// ・_sceneManager は最後に宣言し、最初に破棄する。
	//   シーンの破棄処理（購読解除など）が、下のシステムを使うため。
	// ・_eventBus は最初に宣言し、最後に破棄する。
	//   Subscription が破棄時に EventBus を呼ぶため。
	// ・_context は参照を束ねるだけなので、構築前の _sceneManager を
	//   参照してもよい（ここでは中身を使わない）。
	EventBus _eventBus;
	InputManager _inputManager;
	Time _time;
	EngineContext _context{_eventBus, _inputManager, _time, _sceneManager };
	SceneManager _sceneManager;
};