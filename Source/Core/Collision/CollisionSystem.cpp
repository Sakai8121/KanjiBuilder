#include "Core/Collision/CollisionSystem.h"
#include "Core/Collision/ColliderComponent.h"
#include "Core/GameObject.h"
#include "Core/GameObjectManager.h"
#include <cassert>

namespace
{
	bool IsOverlapping(const CircleShape& a, const CircleShape& b)
	{
		const float dx = b.center.x - a.center.x;
		const float dy = b.center.y - a.center.y;
		const float radiusSum = a.radius + b.radius;
		return (dx * dx + dy * dy) <= (radiusSum * radiusSum);
	}
}

void CollisionSystem::Update(const GameObjectManager& objectManager)
{
	// コライダーが1つ以下でもExitを送る必要があるので、早期returnはしない
	_notifications.clear();
	std::map<PairKey, Contact> current;

	const size_t count = _colliders.size();

	// 衝突ペアの検出と通知データの収集
	for (size_t i = 0; i < count; ++i)
	{
		ICollidable* colliderA = _colliders[i].collidable;
		if (!colliderA->CanCollide())
			continue;

		const ColliderShape shapeA = colliderA->GetShape();

		for (size_t j = i + 1; j < count; ++j)
		{
			ICollidable* colliderB = _colliders[j].collidable;
			if (!colliderB->CanCollide())
				continue;

			if (colliderA->GetOwnerHandle() == colliderB->GetOwnerHandle())
				continue;

			if (!CheckLayerMatch(*colliderA, *colliderB))
				continue;

			if (!CheckShapeOverlap(shapeA, colliderB->GetShape()))
				continue;

			const Side sideA{ _colliders[i].id, colliderA->GetOwnerHandle(), colliderA->GetColliderComponent(), colliderA->GetLayer() };
			const Side sideB{ _colliders[j].id, colliderB->GetOwnerHandle(), colliderB->GetColliderComponent(), colliderB->GetLayer() };
			current.emplace(PairKey{ sideA.id, sideB.id }, Contact{ sideA, sideB });
		}
	}

	// 今回触れている：前回もあればStay、なければEnter
	for (const auto& [key, contact] : current)
	{
		const CollisionState state = _contacts.contains(key) ? CollisionState::Stay : CollisionState::Enter;
		AddNotification(contact.a, contact.b, state);
		AddNotification(contact.b, contact.a, state);
	}

	// 前回だけ触れていた：Exit
	for (const auto& [key, contact] : _contacts)
	{
		if (current.contains(key)) continue;
		AddNotification(contact.a, contact.b, CollisionState::Exit);
		AddNotification(contact.b, contact.a, CollisionState::Exit);
	}

	_contacts = std::move(current); // 次のフレームの「前回」にする

	for (const auto& item : _notifications)
	{
		if (GameObject* target = objectManager.Get(item.targetObject))
		{
			if (target->IsActiveInHierarchy() && !target->IsDestroyed())
				target->NotifyCollision(item.info);
		}
	}
}

void CollisionSystem::Register(ICollidable& collidable)
{
	assert(std::ranges::find(_colliders, &collidable, &Entry::collidable) == _colliders.end());
	_colliders.push_back({ &collidable, ++_nextId });
}


void CollisionSystem::Unregister(ICollidable& collidable)
{
	std::erase_if(_colliders, [&collidable](const Entry& e) { return e.collidable == &collidable; });
}

void CollisionSystem::AddNotification(const Side& target, const Side& other, CollisionState state)
{
	// 削除済みのコライダーは、ポインタを渡さない
	const bool registered = std::ranges::find(_colliders, other.id, &Entry::id) != _colliders.end();
	ColliderComponent* collider = registered ? other.collider : nullptr;

	_notifications.push_back({ target.owner, { other.owner, collider, other.layer, state } });
}

bool CollisionSystem::CheckLayerMatch(const ICollidable& a, const ICollidable& b)
{
	return HasLayer(a.GetMask(), b.GetLayer()) && HasLayer(b.GetMask(), a.GetLayer());
}

bool CollisionSystem::CheckShapeOverlap(const ColliderShape& shapeA, const ColliderShape& shapeB)
{
	return std::visit(
		[](const auto& lhs, const auto& rhs)
		{
			return IsOverlapping(lhs, rhs);
		},
		shapeA,
		shapeB
	);
}
