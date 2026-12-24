#pragma once
#include <vector>
#include <memory>
#include "Core/GameObject.h"
#include "Core/SceneManager.h"
#include "Core/InputManager.h"
#include "Core/Time.h"
#include "Core/EngineContext.h"

class GameEngine
{
public:
	GameEngine(std::unique_ptr<Scene> firstScene);
	void Loop();

private:
	InputManager _input;
	Time _time;
	EngineContext _context{ _input, _time, _sceneManager };
	SceneManager _sceneManager;   // 最後に宣言＝最初に破棄
};