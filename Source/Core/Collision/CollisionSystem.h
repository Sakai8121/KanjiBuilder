#pragma once
#include <vector>
#include "Core/Interface/ICollidable.h"

class GameObjectManager;

class CollisionSystem final
{
public:
	CollisionSystem() = default;
	~CollisionSystem() = default;
	CollisionSystem(CollisionSystem&&) = default;
	CollisionSystem& operator=(CollisionSystem&&) = default;

	// シーンに1つにするためコピー禁止
	CollisionSystem(const CollisionSystem&) = delete;
	CollisionSystem& operator=(const CollisionSystem&) = delete;

	void Update(const GameObjectManager& objectManager);

	void Register(ICollidable& collidable);
	void Unregister(ICollidable& collidable);

private:
	struct PendingNotification
	{
		Handle targetObject;
		CollisionInfo info;
	};

	static bool CheckLayerMatch(const ICollidable& a, const ICollidable& b);
	static bool CheckShapeOverlap(const ColliderShape& shapeA, const ColliderShape& shapeB);

	std::vector<ICollidable*> _colliders;
	// ローカル変数にするとCollisionの衝突発生のたびにヒープ確保が走るため、
	// メンバーとして保持し、毎フレームclear()で確保済みメモリを再利用する
	std::vector<PendingNotification> _notifications;
};