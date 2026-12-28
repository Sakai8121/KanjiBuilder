#include "Core/Scene.h"
#include "Core/GameObject.h"
#include "Core/EngineContext.h"

void Scene::Start(EngineContext& context)
{
	_context = &context;

	// 各シーンのスタート処理を呼ぶ
	OnStart();

	_objectManager.ProcessPendingStarts();
}

void Scene::Shutdown()
{
	_objectManager.DestroyAll();
}

GameObject* Scene::SpawnGameObject()
{
	return _objectManager.Create(this);
}
