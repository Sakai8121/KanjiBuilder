#pragma once
#include <vector>
#include <memory>
#include "Core/Handle.h"
#include "Core/Interface/IDestroyQueue.h"

class GameObject;
class Scene;
struct FrameTime;

class GameObjectManager final : private IDestroyQueue
{
	struct Slot
	{
		std::unique_ptr<GameObject> gameObject = nullptr;
		unsigned int generation = 1; // 初期は１
	};

public:
	GameObjectManager() = default;
	~GameObjectManager() = default;

	// GameObject に this を渡すため、コピー・ムーブを禁止してアドレスを固定する
	GameObjectManager(const GameObjectManager&) = delete;
	GameObjectManager& operator=(const GameObjectManager&) = delete;
	GameObjectManager(GameObjectManager&&) = delete;
	GameObjectManager& operator=(GameObjectManager&&) = delete;

	// GameObjectを生成する。ハンドルも発行して設定している
	GameObject* Create(Scene* scene);

	// Handleを使ってGameObjectを取得する
	GameObject* Get(const Handle& handle) const;

	// シーン内の全有効オブジェクトの更新
	void UpdateAll(const FrameTime& time);

	// 破棄フラグが立ったオブジェクトの遅延破棄（GC）
	void ProcessGC();

	// Start処理を未実行のオブジェクトキュー（シーン初期化以外の動的スポーンに対応するため）
	void ProcessPendingStarts();

	// シーン破棄時に全ゲームオブジェクトのOnDestroyを呼ぶ処理
	void DestroyAll();

private:
	std::vector<Slot> _slots;
	// 削除されて空いたスロットのインデックスを保持する配列
	std::vector<unsigned int> _freeIndices;
	// Start待ちのハンドル一覧（動的スポーン時のStartの呼び出しに対応するため）
	std::vector<Handle> _pendingStarts;
	// Detroy待ちのハンドル一覧（OnDestroy内でオブジェクトが破棄されても問題ないようにするためと最適化）
	std::vector<Handle> _pendingDestroys;

	// OnDestroyを実行中かどうかを表す
	// シーン破棄中のOnDestroyで新しく生成したオブジェクトは、OnDestroyが呼ばれずに解放されてしまう恐れがあるため、
	// OnDestoryで新しくオブジェクトを生成しないというプログラムの決まりを作る。ただ、ミスはあるため
	// このフラグが立っている間 = OnDestory内でゲームオブジェクトを生成した場合はDebug実行で停止する仕組みにする
	bool _isProcessingGC = false;

	IDestroyQueue& _iDestroyQueue = *this; // これをGameObjectに渡す

	// Handleを使ってGameObjectを削除する（実際の解放（ProcessGC専用））
	void Remove(const Handle& handle);

	// GameObjectから破棄することを要求される（削除予約）
	// IDestroyQueue を介して継承
	void RegisterDestroy(const Handle& handle) override;
};