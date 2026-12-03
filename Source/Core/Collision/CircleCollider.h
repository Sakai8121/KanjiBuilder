#pragma once
#include "Core/Collision/ColliderComponent.h"

class CircleCollider : public ColliderComponent
{
public:
	CircleCollider(float radius, Vector2 offset,
		CollisionLayer layer, CollisionLayer mask, bool isTrigger = true)
		:_radius(radius), _offset(offset), ColliderComponent(layer, mask, isTrigger){ }

	// ColliderComponent
	ColliderShape GetShape() const override;

	void SetRadius(float radius) { _radius = radius; }
	float GetRadius() const { return _radius; }
	void SetOffset(Vector2 offset) { _offset = offset; }
	Vector2 GetOffset() const { return _offset; }
private:
	float _radius = 10.0f;
	Vector2 _offset = { 0, 0 };
};

