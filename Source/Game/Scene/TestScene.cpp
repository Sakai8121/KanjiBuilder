#include "Game/Scene/TestScene.h"
#include "Core/Renderer/ShapeRendererComponent.h"
#include "Core/GameObject.h"
#include "Core/Collision/CircleCollider.h"
#include "Core/EngineContext.h"
#include "Core/Logger.h"
#include "Core/Component.h"
#include "Core/FrameTime.h"
#include <functional>

namespace
{
	// StartとUpdateを初回のみログに出す
	class LifecycleLogger : public Component
	{
	public:
		// 名前でどのテストのログかを区別する
		explicit LifecycleLogger(std::string name, std::function<void()> onStart = {})
			: _name(std::move(name)), _onStart(std::move(onStart)) {}

	private:
		std::string _name;
		std::function<void()> _onStart;
		bool _updated = false;

		void Start() override 
		{ 
			Log::Info(_name + " Start");
			if (_onStart) _onStart();
		}
		void Update(const FrameTime&) override
		{
			if (_updated) return;
			Log::Info(_name + " Update");
			_updated = true;
		}
		void OnDestroy() override { Log::Info(_name + " OnDestroy"); }
	};

	// 決まったフレームでテスト操作をする
	class LifecycleTestRunner : public Component
	{
	public:
		LifecycleTestRunner(GameObject* dummy, GameObject* host) : _dummy(dummy), _host(host) {}

	private:
		GameObject* _dummy; // 破棄してスロットを空ける用
		GameObject* _host;  // 実行中にコンポーネントを追加される用
		LifecycleLogger* _inactiveLogger = nullptr;
		int _frame = 0;

		void Update(const FrameTime&) override
		{
			switch (++_frame)
			{
				// テストA：再利用スロットでもStartが先
			case 1:
				_dummy->Destroy();
				break;
			case 3:
				GetScene()->SpawnGameObject()->AddComponent<LifecycleLogger>("A");
				break;

				// テストB：非アクティブで追加し、後で有効化
			case 10:
				_inactiveLogger = _host->AddComponent<LifecycleLogger>("B");
				_inactiveLogger->SetActive(false);
				Log::Info("B added (inactive)");
				break;
			case 15:
				Log::Info("B activate");
				_inactiveLogger->SetActive(true);
				break;

				// テストC：アクティブのまま実行中に追加
			case 20:
				Log::Info("C add");
				_host->AddComponent<LifecycleLogger>("C");
				break;
			}
		}
	};

	class DestroyTestRunner : public Component
	{
	public:
		explicit DestroyTestRunner(GameObject* host) : _host(host) {}

	private:
		GameObject* _host;
		LifecycleLogger* _target = nullptr; // 後で削除する対象
		int _frame = 0;

		void Update(const FrameTime&) override
		{
			switch (++_frame)
			{
				// D：Start済みを削除
			case 30: _target = _host->AddComponent<LifecycleLogger>("D"); break;
			case 33:
				Log::Info("D destroy");
				_target->Destroy();
				_target = nullptr;
				break;

				// E：Start前に削除
			case 40: _host->AddComponent<LifecycleLogger>("E")->Destroy(); break;

				// F：StartでGを削除
			case 50:
				_host->AddComponent<LifecycleLogger>("F", [this] { _target->Destroy(); });
				_target = _host->AddComponent<LifecycleLogger>("G");
				break;

				// Transformは削除できない
			case 60: _host->GetTransform()->Destroy(); break;

				// H：コンポーネントとオブジェクトを同時に削除
			case 70: _target = _host->AddComponent<LifecycleLogger>("H"); break;
			case 73:
				Log::Info("H and host destroy");
				_target->Destroy();
				_host->Destroy();
				_target = nullptr;
				_host = nullptr;
				break;
			}
		}
	};

	class TimeLogger : public Component
	{
		bool _logged = false;
		void Update(const FrameTime& time) override
		{
			if (_logged) return;
			_logged = true;
			Log::Info(std::to_string(time.deltaTime / time.unscaledDeltaTime));
		}
	};

	class HierarchyTestRunner : public Component
	{
	public:
		explicit HierarchyTestRunner(GameObject* parent) : _parent(parent) {}
	private:
		GameObject* _parent;
		int _frame = 0;

		void Update(const FrameTime&) override
		{
			switch (++_frame)
			{
			case 90: 
				Log::Info("P activate"); 
				_parent->SetActive(true); 
				break;

			case 100: 
				Log::Info("P destroy");  
				_parent->Destroy(); 
				_parent = nullptr; 
				break;
			}
		}
	};
}

void TestScene::OnStart()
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
	translucentObj->AddComponent<ShapeRendererComponent>(25.0f, Color(60, 220, 100, 100), true, RenderLayer::Unit, 10);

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

	// ライフサイクルのテスト（runnerはdummyより先に生成する）
	auto* runner = SpawnGameObject();
	auto* dummy = SpawnGameObject();
	auto* host = SpawnGameObject();
	runner->AddComponent<LifecycleTestRunner>(dummy, host);

	auto* destroyHost = SpawnGameObject();
	SpawnGameObject()->AddComponent<DestroyTestRunner>(destroyHost);

	// タイムスケールのテスト
	SetTimeScale(2.0f);
	auto* timeObj = SpawnGameObject();
	timeObj->SetLocalTimeScale(0.25f);
	timeObj->AddComponent<TimeLogger>();

	// Transformの親子が連動して削除されることのテスト
	auto* p = SpawnGameObject();
	auto* c = SpawnGameObject();
	c->GetTransform()->SetParent(p->GetTransform());
	p->GetTransform()->SetParent(c->GetTransform()); // 循環：無視される
	p->AddComponent<LifecycleLogger>("P");
	c->AddComponent<LifecycleLogger>("C");
	p->SetActive(false);
	SpawnGameObject()->AddComponent<HierarchyTestRunner>(p);
}