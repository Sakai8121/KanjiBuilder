#pragma once

#include "Core/Component.h"
#include "Core/Handle.h"
#include "Core/TransformComponent.h"
#include "Core/Interface/IDestroyQueue.h"
#include <vector>
#include <memory>
#include <utility>

class GameObjectManager;

// コンポーネントを入れるだけの入れ物。継承しない
class GameObject final
{
public:
	GameObject(Handle handle, Scene* scene, IDestroyQueue& iDestroyQueue) :
		_handle(handle), _scene(scene), _iDestroyQueue(iDestroyQueue)
	{
		_transform = AddComponent<TransformComponent>();
	}
	~GameObject() = default;

	void Start();
	void Update(const FrameTime& time);
	Handle GetHandle() const { return _handle; }

	void SetActive(bool isActive) { _isActive = isActive; }
	bool IsActive() const { return _isActive; }
	bool IsStarted() const { return _isStarted; }
	bool IsActiveInHierarchy() const; // 親もすべて有効ならtrue
	bool IsRunnable() const { return _isStarted && IsActiveInHierarchy() && !_isDestroyed; }

	void StartPendingComponents(); // コンポーネントの追加待ちを反映してStartする
	void RemoveDestroyedComponents(); // コンポーネントの実際の破棄の処理

	// 衝突検知したときに全コンポーネントに通知する
	void NotifyCollision(const CollisionInfo& info);

	// Update中に呼ばれるDestroyでフラグを立てるだけ
	void Destroy();
	bool IsDestroyed() const { return _isDestroyed; }
	// 遅延破棄の処理
	void OnDestroy();

	// TransformComponentは専用アクセサを用意しておく
	TransformComponent* GetTransform() const { return _transform; }

	// このゲームオブジェクトが所属するシーンの公開
	Scene* GetScene() const { return _scene; }

	// GameObjectごとのローカルタイムスケールに関するメソッド
	void SetLocalTimeScale(float scale) { _localTimeScale = std::max(scale, 0.0f); }
	float GetLocalTimeScale() const { return _localTimeScale; }

	// コンポーネントを追加し、参照用の生ポインタを返す
	template <typename T, typename... Args>
	T* AddComponent(Args&&... args)
	{
		auto comp = std::make_unique<T>(
			std::forward<Args>(args)...
		);

		T* rawPtr = comp.get();

		rawPtr->_gameObject = this;
		// Start後は追加待ちへ（走査中の_componentsを変えないため）
		auto& list = _isStarted ? _addedComponents : _components;
		list.push_back(std::move(comp));

		// 所有者（gameObject）が確定した後に行う初期化
		// スタティックキャストをするのは、OnAttachの誤呼び出しを防ぐためにProtectedにしておきたくて、
		// Component基底だけがGameObjectのfriendクラスだから。
		static_cast<Component*>(rawPtr)->OnAttach();
		return rawPtr;
	}

	// 指定した型のコンポーネントを探して、生ポインタを返す
	template <typename T>
	T* GetComponent()
	{
		for (auto& comp : _components)
		{
			if (T* casted = dynamic_cast<T*>(comp.get()))
			{
				return casted;
			}
		}

		for (auto& comp : _addedComponents)
		{
			if (T* casted = dynamic_cast<T*>(comp.get()))
			{
				return casted;
			}
		}

		return nullptr;
	}

private:
	std::vector<std::unique_ptr<Component>> _components;
	// Start後に追加されてまだ反映していないコンポーネント
	std::vector<std::unique_ptr<Component>> _addedComponents;
	TransformComponent* _transform = nullptr;
	Scene* _scene = nullptr;
	IDestroyQueue& _iDestroyQueue;

	// ゲームオブジェクトがアクティブかどうか
	bool _isActive = true;	
	// 遅延破棄用
	bool _isDestroyed = false;
	// Start前のUpdateを防ぐためのフラグ
	bool _isStarted = false;

	// 無効な状態があることに注意。デフォルト初期化は無効な状態で初期化される
	Handle _handle;

	// ゲームオブジェクトごとのローカルタイムスケール
	float _localTimeScale = 1.0f;
};