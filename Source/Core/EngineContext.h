#pragma once

class InputManager;
class Time;
class SceneManager;

struct EngineContext
{
	InputManager& input;
	Time& time;
	SceneManager& scenes;
};