#pragma once  
#include <vector>  
#include <memory>
#include <algorithm>
#include "Core/GameObjectManager.h"
#include "Core/GameObject.h"
#include "Core/RenderSystem.h"
#include "Core/Collision/CollisionSystem.h"
#include "Core/FrameTime.h"

struct EngineContext;

class Scene  
{  
public:
	Scene() = default;
	virtual ~Scene() = default;

	void Start(EngineContext& context);
	void Update(float frameDt)
	{
		// シーン全体のTimeScaleをScaledDeltaTimeの方にかける
		const FrameTime time{ frameDt * _timeScale, frameDt };

		// GameObjectのUpdateをして、座標が決定してから当たり判定
		_objectManager.UpdateAll(time);
		_collisionSystem.Update(_objectManager);
	}
	void Draw() { _renderSystem.Render(); }
	void ProcessGC() { _objectManager.ProcessGC(); }
	void Shutdown(); // 破棄する前に呼ぶ

	void SetTimeScale(float scale) { _timeScale = std::max(scale, 0.0f); }
	float GetTimeScale() const { return _timeScale; }

	// 派生シーンやコンポーネントからオブジェクトを生成する唯一の窓口
	GameObject* SpawnGameObject();
	GameObject* FindGameObject(const Handle& handle) const { return _objectManager.Get(handle); }
	RenderSystem& GetRenderSystem() { return _renderSystem; }
	CollisionSystem& GetCollisionSystem() { return _collisionSystem; }
protected:
	virtual void OnStart() {};
	EngineContext& GetContext() const { return *_context; }

private:
	float _timeScale = 1.0f;
	EngineContext* _context = nullptr;

	// 依存されるシステム類を先に宣言し、_objectManager を最後に破棄させる
	RenderSystem _renderSystem;
	CollisionSystem _collisionSystem;
	GameObjectManager _objectManager;
};
