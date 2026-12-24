#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Core/GameObjectManager.h"

void GameObject::Start()
{
	if (_isStarted || !_isActive || _isDestroyed) return;
	_isStarted = true;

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
	if (!_isStarted || !_isActive || _isDestroyed) return;

	float scaleDt = deltaTime * _localTimeScale;
	for (auto& comp : _components)
	{
		if (comp->IsActive())
		{
			comp->Update(scaleDt);
		}
	}
}

void GameObject::NotifyCollision(const CollisionInfo& info)
{
	for (auto& comp : _components)
	{
		if (comp->IsActive())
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
}