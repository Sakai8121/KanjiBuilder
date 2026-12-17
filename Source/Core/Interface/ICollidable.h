#pragma once
#include "Core/Collision/CollisionInfo.h"

class ColliderComponent;

class ICollidable
{
public:
	virtual ~ICollidable() = default;

	virtual bool CanCollide() const = 0;
	virtual Handle GetOwnerHandle() const = 0;
	virtual CollisionLayer GetLayer() const = 0;
	virtual CollisionLayer GetMask() const = 0;
	virtual bool IsTrigger() const = 0;
	virtual ColliderShape GetShape() const = 0;
	virtual ColliderComponent* GetColliderComponent() = 0;
};

