#pragma once
#include <memory>

class Scene;

class Application
{
public:
	bool Initialize();
	void Run(std::unique_ptr<Scene> firstScene);
	void Finalize();
};