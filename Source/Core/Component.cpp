#include "Core/Component.h"
#include "Core/GameObject.h"

void Component::SetActive(bool isActive)
{
	_isActive = isActive;
}

bool Component::IsActive() const
{
	return _isActive;
}

void Component::Destroy()
{
	// Transformは必須なので削除させない（_transformが無効になるため）
	if (_gameObject != nullptr && this == _gameObject->GetTransform())
	{
		return;
	}
	_isDestroyed = true; // 実際の削除はProcessGCで行う
}

Scene* Component::GetScene() const
{
	return _gameObject->GetScene();
}
