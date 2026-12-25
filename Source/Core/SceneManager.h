#pragma once
#include <memory>
#include <source_location>
#include <vector>
#include "Core/Scene.h"

// 予約するアクションの種類
enum class SceneAction { None, Push, Pop, Change };

struct EngineContext;

class SceneManager final
{
public:
	SceneManager() = default;
	~SceneManager();
	SceneManager(const SceneManager&) = delete;
	SceneManager& operator=(const SceneManager&) = delete;
	SceneManager(SceneManager&&) = delete;
	SceneManager& operator=(SceneManager&&) = delete;

	void Init(EngineContext& context, std::unique_ptr<Scene> firstScene);
	void Update(float frameDt);
	void Draw();
	void ProcessGC();

	// 毎フレームの最後（GCのあと等）に呼ばれ、予約された遷移を実際に実行する
	void ApplyPendingAction();

	// 外部から呼ばれる遷移要求（即時実行せず予約だけする）
	void RequestPush(std::unique_ptr<Scene> scene, const std::source_location& location = std::source_location::current());
	void RequestPop(const std::source_location& location = std::source_location::current());
	void RequestChange(std::unique_ptr<Scene> scene, const std::source_location& location = std::source_location::current());

private:
	// スタックと予約状態
	std::vector<std::unique_ptr<Scene>> _stackScenes;
	SceneAction _pendingAction = SceneAction::None;
	std::unique_ptr<Scene> _pendingScene;

	// GameEngineがEngineContextを保持しているから寿命の関係で生ポインタで問題ない
	EngineContext* _context = nullptr;

	// 実際のシーン遷移予約処理を全て引き受ける関数
	void RegisterPendingAction(
		SceneAction action,
		std::unique_ptr<Scene> scene,
		const std::source_location& location);

	// シーン破棄時の処理
	void PopScene();
};