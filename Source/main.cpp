#include "DxLib.h"
#include "Core/Application.h"
#include "Core/Logger.h"
#include <memory>
#include "Game/Scene/GameScene.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	Application application;
	if (application.Initialize()) 
	{
		// 最初のシーンはとりあえずGameScene
		application.Run(std::make_unique<GameScene>());
	}
	application.Finalize();

	return 0;
}