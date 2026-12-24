#include "Game/Scene/GameScene.h"
#include "Core/Renderer/ShapeRendererComponent.h"
#include "Core/GameObject.h"
#include "Core/Collision/CircleCollider.h"
#include "Core/EngineContext.h"
#include "Core/Logger.h"
#include "Core/Component.h"

namespace
{
	class LogComponent : public Component
	{
		bool _logged = false;
		void Start() override { Log::Info("Start\n"); }
		void Update(float) override
		{
			if (!_logged) Log::Info("Update\n");
			_logged = true;
		}
	};

	class TestSpawner : public Component
	{
	public:
		explicit TestSpawner(GameObject* dummy) : _dummy(dummy) {}
	private:
		GameObject* _dummy;
		int _frame = 0;
		void Update(float) override
		{
			++_frame;
			if (_frame == 1) _dummy->Destroy();   // 場所を空ける
			if (_frame == 3) GetScene()->SpawnGameObject()->AddComponent<LogComponent>(); // 再利用
		}
	};
}

void GameScene::OnStart()
{
	// レンダリングのテスト
	
	// Order10：赤くて小さな矩形
	auto* frontObj = SpawnGameObject();
	frontObj->GetTransform()->SetLocalPosition({ 300.0f, 300.0f });
	frontObj->AddComponent<ShapeRendererComponent>(50.0f, 50.0f, Color::Red(), true, RenderLayer::Unit, 10);

	// Order0: 青い大きな矩形
	auto* backObj = SpawnGameObject();
	backObj->GetTransform()->SetLocalPosition({ 300.0f, 300.0f });
	backObj->AddComponent<ShapeRendererComponent>(120.0f, 120.0f, Color::Blue(), true, RenderLayer::Unit, 0);

	// Order15: 緑色の半透明な少し中心をずらした円
	auto* translucentObj = SpawnGameObject();
	translucentObj->GetTransform()->SetLocalPosition({ 325.0f, 325.0f });
	translucentObj->AddComponent<ShapeRendererComponent>(25.0f, Color( 60, 220, 100, 100), true, RenderLayer::Unit, 10);

	// 背景レイヤー：白い大きな円
	auto* rangeObj = SpawnGameObject();
	rangeObj->GetTransform()->SetLocalPosition({ 300.0f, 300.0f });
	rangeObj->AddComponent<ShapeRendererComponent>(150.0f, Color::White(), false, RenderLayer::Background, 0);

	// イベントバステスト
	_testSubscription = GetContext().eventBus.Subscribe<TestEvent>(
		[](const TestEvent& e)
		{
			if (e.value == 42) Log::Info("TestEvent OK\n");
		});

	GetContext().eventBus.Publish(TestEvent{ 42 });

	// スタートとアップデートの順序テスト
	auto* spawner = SpawnGameObject();
	auto* dummy = SpawnGameObject();
	spawner->AddComponent<TestSpawner>(dummy);
}