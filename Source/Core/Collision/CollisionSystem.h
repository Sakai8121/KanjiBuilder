#pragma once
#include <vector>
#include <cstdint>
#include <map>
#include <utility>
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
	// IDは再利用しないので、同じアドレスの別コライダーと混同しない
	struct Entry 
	{ 
		ICollidable* collidable; 
		std::uint64_t id; 
	};

	struct Side   // ペアの片側の情報
	{
		std::uint64_t id;
		Handle owner;
		ColliderComponent* collider;
		CollisionLayer layer;
	};

	struct Contact { Side a; Side b; };

	using PairKey = std::pair<std::uint64_t, std::uint64_t>; // using: 型に別名を付ける
	struct PendingNotification { Handle targetObject; CollisionInfo info; };

	void AddNotification(const Side& target, const Side& other, CollisionState state);
	static bool CheckLayerMatch(const ICollidable& a, const ICollidable& b);
	static bool CheckShapeOverlap(const ColliderShape& shapeA, const ColliderShape& shapeB);

	std::vector<Entry> _colliders;
	std::map<PairKey, Contact> _contacts; // 前回のフレームで触れていたペア
	// ローカル変数にするとCollisionの衝突発生のたびにヒープ確保が走るため、
	// メンバーとして保持し、毎フレームclear()で確保済みメモリを再利用する
	std::vector<PendingNotification> _notifications;
	std::uint64_t _nextId = 0;
};