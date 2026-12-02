#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Core/GameObjectManager.h"

void GameObject::Start()
{
	if (!_isActive) return;
	for (auto& comp : _components)
	{
		if (comp->IsActive())
		{
			comp->Start();
		}
	}
}

void GameObject::Update(float deltaTime)
{
	if (!_isActive) return;
	for (auto& comp : _components)
	{
		if (comp->IsActive())
		{
			comp->Update(deltaTime);
		}
	}
}

void GameObject::NotifyCollision(const CollisionInfo& info)
{
	for (auto& comp : _components)
	{
		if (comp->IsActive())
		{
			comp->OnCollistion(info);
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
}