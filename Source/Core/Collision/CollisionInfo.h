#pragma once

#include "Core/Handle.h"
#include "Core/Vector2.h"
#include <cstdint>
#include <variant>

class ColliderComponent;

// 衝突レイヤー（ビットマスク対応）
enum class CollisionLayer : std::uint32_t
{
	None = 0,
	Tower = 1 << 0,
	Enemy = 1 << 1,
	Bullet = 1 << 2,
	All = 0xFFFFFFFF
};

constexpr CollisionLayer operator|(CollisionLayer a, CollisionLayer b)
{
	return static_cast<CollisionLayer>(
		static_cast<std::uint32_t>(a) | static_cast<std::uint32_t>(b));
}

constexpr CollisionLayer operator&(CollisionLayer a, CollisionLayer b)
{
	return static_cast<CollisionLayer>(
		static_cast<std::uint32_t>(a) & static_cast<std::uint32_t>(b));
}

constexpr bool HasLayer(CollisionLayer mask, CollisionLayer target)
{
	return (static_cast<std::uint32_t>(mask) & static_cast<std::uint32_t>(target)) != 0;
}

// 形状定義（将来 BoxShape 等を追加して std::variant に並べる）
struct CircleShape
{
	Vector2 center;
	float radius = 0.0f;
};

using ColliderShape = std::variant<CircleShape>;

// 将来のステートフル判定（Enter / Stay / Exit）用予約
// とりあえずEnterのみ
enum class CollisionState
{
	Enter,
	//Stay,
	//Exit
};

// コンポーネントへ通知される衝突情報
struct CollisionInfo
{
	Handle otherObject;
	ColliderComponent* otherCollider = nullptr;
	CollisionLayer otherLayer = CollisionLayer::None;
	CollisionState state = CollisionState::Enter;
};