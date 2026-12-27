#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Core/GameObjectManager.h"
#include "Core/FrameTime.h"

void GameObject::Start()
{
	if (_isStarted || !IsActiveInHierarchy() || _isDestroyed) return;
	_isStarted = true;
	StartPendingComponents();
}

void GameObject::Update(const FrameTime& time)
{
	if (!IsRunnable()) return;

	// ローカル倍率はdeltaTimeにだけ掛ける
	const FrameTime localTime{ time.deltaTime * _localTimeScale, time.unscaledDeltaTime };

	for (auto& comp : _components)
	{
		if (comp->IsRunnable())
		{
			comp->Update(localTime);
		}
	}
}

bool GameObject::IsActiveInHierarchy() const
{
	if (!_isActive) return false;

	const TransformComponent* parent = _transform->GetParent();
	// 親がなければtrue。あれば親に聞く（再帰）
	return parent == nullptr || parent->GetGameObject()->IsActiveInHierarchy();
}

void GameObject::StartPendingComponents()
{
	if (!IsRunnable()) return;

	std::vector<std::unique_ptr<Component>> added;
	added.swap(_addedComponents);

	for (auto& comp : added)
	{
		_components.push_back(std::move(comp));
	}

	// 追加分に限らず、未Startでアクティブなものを全部Start(追加時に非アクティブなコンポーネントのStartを拾うため)
	for (auto& comp : _components)
	{
		if (comp->_isStarted || comp->_isDestroyed || !comp->IsActive()) continue;
		comp->_isStarted = true; // 二重呼び出しを防ぐため先に立てる
		comp->Start();           // ここでの追加は_addedComponentsに入る
	}

}

void GameObject::RemoveDestroyedComponents()
{
	if (_isDestroyed) return; // オブジェクトごと消える場合はそちらに任せる

	std::vector<std::unique_ptr<Component>> removed;

	// ラムダ式に変数を入れて2つのリストで使いまわす
	auto extract = [&removed](std::vector<std::unique_ptr<Component>>& list)
	{
		for (auto& comp : list)
		{ 
			if (comp->IsDestroyed())
				removed.push_back(std::move(comp));
		}
		std::erase(list, nullptr); // 空になった要素を詰める
	};
	extract(_components);
	extract(_addedComponents);

	// リストを整理してから呼ぶ（OnDestroy内で追加されても壊れない）
	for (auto& comp : removed) comp->OnDestroy();
}

void GameObject::NotifyCollision(const CollisionInfo& info)
{
	for (auto& comp : _components)
	{
		if (comp->IsRunnable())
		{
			comp->OnCollision(info);
		}
	}
}

void GameObject::Destroy()
{
	if (_isDestroyed) return;
	_isDestroyed = true;

	if (_objectManager != nullptr)
	{
		_objectManager->RegisterDestroy(_handle);
	}
}

void GameObject::OnDestroy()
{
	for (auto& comp : _components)
	{
		comp->OnDestroy();
	}

	for (auto& comp : _addedComponents)
	{
		comp->OnDestroy();
	}

	// 子のDestroyが、さらに孫を削除する
	for (TransformComponent* child : _transform->GetChildren())
	{
		child->GetGameObject()->Destroy();
	}
}