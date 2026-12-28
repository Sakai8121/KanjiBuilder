#pragma once
#include "Core/Scene.h"
#include "Core/EventBus.h"

struct TestEvent { int value; };

class TestScene : public Scene
{
	void OnStart() override;
	// テスト用
	Subscription _testSubscription;
};

