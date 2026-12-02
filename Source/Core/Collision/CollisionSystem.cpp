#include "Core/Collision/CollisionSystem.h"

void CollisionSystem::Update(const GameObjectManager& objectManager)
{
}

void CollisionSystem::Register(ICollidable& collidable)
{
}

void CollisionSystem::Unregister(ICollidable& collidable)
{
}

bool CollisionSystem::CheckLayerMatch(const ICollidable& a, const ICollidable& b)
{
	return false;
}

bool CollisionSystem::CheckShapeOverlap(const ColliderShape& shapeA, const ColliderShape& shapeB)
{
	return false;
}
