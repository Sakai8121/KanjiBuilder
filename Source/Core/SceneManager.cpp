#include "Core/SceneManager.h"
#include "Core/Logger.h"

SceneManager::~SceneManager()
{
	while (!_stackScenes.empty()) PopScene();
}

void SceneManager::RequestPush(std::unique_ptr<Scene> scene, const std::source_location& location)
{
	RegisterPendingAction(SceneAction::Push, std::move(scene), location);
}

void SceneManager::RequestPop(const std::source_location& location)
{
	// PopにはSceneが不要なので、nullptrを渡す
	RegisterPendingAction(SceneAction::Pop, nullptr, location);
}

void SceneManager::RequestChange(std::unique_ptr<Scene> scene, const std::source_location& location)
{
	RegisterPendingAction(SceneAction::Change, std::move(scene), location);
}

void SceneManager::RegisterPendingAction(
	SceneAction action,
	std::unique_ptr<Scene> scene,
	const std::source_location& location)
{
	if (_pendingAction != SceneAction::None)
	{
		Log::Error("同一フレーム内で複数のシーン操作が要求されました。", location);
		return;
	}

	_pendingAction = action;
	_pendingScene = std::move(scene); // Popの場合はnullptrが入るが問題ない
}

void SceneManager::ApplyPendingAction()
{
	// 先に退避する（OnStart内の次の要求を受け付けるため）
	const SceneAction action = std::exchange(_pendingAction, SceneAction::None);
	std::unique_ptr<Scene> scene = std::move(_pendingScene);

	switch (action)
	{
	case SceneAction::None:
		break;
	case SceneAction::Push:
		_stackScenes.push_back(std::move(scene));
		_stackScenes.back()->Start(*_context);
		break;
	case SceneAction::Pop:
		if (!_stackScenes.empty()) PopScene();
		break;
	case SceneAction::Change:
		while (!_stackScenes.empty()) PopScene();

		_stackScenes.push_back(std::move(scene));
		_stackScenes.back()->Start(*_context);
		break;
	}
}

void SceneManager::Init(EngineContext& context, std::unique_ptr<Scene> firstScene)
{
	_context = &context;

	_stackScenes.push_back(std::move(firstScene));
	_stackScenes.back()->Start(context);
}

void SceneManager::Update(float frameDt)
{
	if (!_stackScenes.empty()) 
	{
		_stackScenes.back()->Update(frameDt);
	}
}

void SceneManager::Draw()
{
	for (auto& scene : _stackScenes) 
	{
		scene->Draw();
	}
}

void SceneManager::ProcessGC()
{
	if (!_stackScenes.empty()) 
	{
		_stackScenes.back()->ProcessGC();
	}
}

void SceneManager::PopScene()
{
	_stackScenes.back()->Shutdown();
	_stackScenes.pop_back();
}