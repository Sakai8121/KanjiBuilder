#include "Core/Collision/CircleCollider.h"
#include "Core/TransformComponent.h"
#include "Core/GameObject.h"

ColliderShape CircleCollider::GetShape() const
{
	const GameObject* owner = GetGameObject();
	if (owner == nullptr)
	{
		return CircleShape{ _offset, _radius };
	}

	const TransformComponent* transform = owner->GetTransform();
	if (transform == nullptr)
	{
		return CircleShape{ _offset, _radius };
	}

	const Vector2 pos = transform->GetWorldPosition();
	const Vector2 scale = transform->GetWorldScale();
	const float maxScale = std::max(scale.x, scale.y);

	const Vector2 worldCenter{
		pos.x + _offset.x * scale.x,
		pos.y + _offset.y * scale.y
	};

	return CircleShape{ worldCenter, _radius * maxScale };
}