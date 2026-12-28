#pragma once

class EventBus;
class InputManager;
class Time;
class SceneManager;

struct EngineContext
{
	EventBus& eventBus;
	InputManager& inputManager;
	Time& time;
	SceneManager& sceneManager;
};