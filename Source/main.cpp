#include "DxLib.h"
#include "Core/Application.h"
#include "Core/Logger.h"
#include <memory>
#include "Game/Scene/GameScene.h"
#include "Game/Scene/TestScene.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	Application application;
	if (application.Initialize()) 
	{
		// 最初のシーンの設定
		application.Run(std::make_unique<TestScene>());
	}
	application.Finalize();

	return 0;
}