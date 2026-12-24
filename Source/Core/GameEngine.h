#pragma once
#include <vector>
#include <memory>
#include "Core/GameObject.h"
#include "Core/SceneManager.h"

class GameEngine
{
public:
	GameEngine(std::unique_ptr<Scene> firstScene);
	void Loop();
};