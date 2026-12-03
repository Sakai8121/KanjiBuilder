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
	const size_t count = _colliders.size();
	// コライダーが2つ以上ない場合は当たり判定を行う必要がないので早期リターン
	if (count < 2)
		return;

	_notifications.clear();

	// 判定ループ中に直接 NotifyCollision を呼ぶと、OnCollision 内でのオブジェクト生成や
	// SetActive によって _colliders の走査が壊れるため、検出と通知を2段階に分ける。
	
	// 衝突ペアの検出と通知データの収集
	for (size_t i = 0; i < count - 1; ++i)
	{
		ICollidable* colliderA = _colliders[i];
		if (!colliderA->CanCollide())
			continue;

		const ColliderShape shapeA = colliderA->GetShape();

		for (size_t j = i + 1; j < count; ++j)
		{
			ICollidable* colliderB = _colliders[j];
			if (!colliderB->CanCollide())
				continue;

			if (colliderA->GetOwnerHandle() == colliderB->GetOwnerHandle())
				continue;

			if (!CheckLayerMatch(*colliderA, *colliderB))
				continue;

			if (!CheckShapeOverlap(shapeA, colliderB->GetShape()))
				continue;

			_notifications.push_back(PendingNotification{
				colliderA->GetOwnerHandle(),
				CollisionInfo{ colliderB->GetOwnerHandle(), colliderB->GetColliderComponent(), colliderB->GetLayer(), CollisionState::Enter }
				});

			_notifications.push_back(PendingNotification{
				colliderB->GetOwnerHandle(),
				CollisionInfo{ colliderA->GetOwnerHandle(), colliderA->GetColliderComponent(), colliderA->GetLayer(), CollisionState::Enter }
				});
		}
	}

	// 遅延破棄(GC)のためメモリ上は安全だが、同フレーム内の別衝突で既に Destroy() された
	// オブジェクトへ通知すると二重処理（単体弾が2体に当たる等）が起きるため target の生存を確認する。
	// ※ 相手側(other)の破棄状態まで確認する案も検討したが、例えば同時ヒットした別の弾が
	//    敵をすり抜ける不自然な挙動になるため、target のみを確認する仕様としている。
	for (const auto& item : _notifications)
	{
		if (GameObject* target = objectManager.Get(item.targetObject))
		{
			if (target->IsActive() && !target->IsDestroyed())
			{
				target->NotifyCollision(item.info);
			}
		}
	}
}

void CollisionSystem::Register(ICollidable& collidable)
{
	assert(std::find(_colliders.begin(), _colliders.end(), &collidable) == _colliders.end());
	_colliders.push_back(&collidable);
}

void CollisionSystem::Unregister(ICollidable& collidable)
{
	std::erase(_colliders, &collidable);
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
