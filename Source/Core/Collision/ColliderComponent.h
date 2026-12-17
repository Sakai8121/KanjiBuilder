#pragma once
#include "Core/Component.h"
#include "Core/Interface/ICollidable.h"

class ColliderComponent : public Component, public ICollidable
{
public:
	ColliderComponent(CollisionLayer layer, CollisionLayer mask, bool isTrigger = true)
		: _collisionLayer(layer), _maskLayer(mask), _isTrigger(isTrigger){ }

	// ICollidable
	bool CanCollide() const override;
	Handle GetOwnerHandle() const override;
	CollisionLayer GetLayer() const override { return _collisionLayer; }
	CollisionLayer GetMask() const override { return _maskLayer; }
	bool IsTrigger() const override { return _isTrigger; }
	ColliderComponent* GetColliderComponent() override { return this; }

	void SetLayer(CollisionLayer collisionLayer) { _collisionLayer = collisionLayer; }
	void SetMask(CollisionLayer maskLayer) { _maskLayer = maskLayer; }
	void SetTrigger(bool isTrigger) { _isTrigger = isTrigger; }

protected:
	// Call Super 防止のため final で封印し、派生クラスには専用フックを公開する
	void OnAttach() final;
	void OnDestroy() final;

	virtual void OnColliderAttach() {}
	virtual void OnColliderDestroy() {}

private:
	CollisionLayer _collisionLayer;
	CollisionLayer _maskLayer;
	bool _isTrigger;
};