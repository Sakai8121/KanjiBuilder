#include "ColliderComponent.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"

bool ColliderComponent::CanCollide() const
{
    const GameObject* owner = GetGameObject();
    if (owner == nullptr)
        return false;

    return IsActive() && owner->IsStarted() && owner->IsActive() && !owner->IsDestroyed();
}

Handle ColliderComponent::GetOwnerHandle() const
{
    const GameObject* owner = GetGameObject();
    return (owner != nullptr) ? owner->GetHandle() : Handle{};
}

void ColliderComponent::OnAttach()
{
    if (GameObject* owner = GetGameObject())
    {
        if (Scene* scene = owner->GetScene())
        {
            scene->GetCollisionSystem().Register(*this);
        }
    }

    OnColliderAttach();
}

void ColliderComponent::OnDestroy()
{
    OnColliderDestroy();

    if (GameObject* owner = GetGameObject())
    {
        if (Scene* scene = owner->GetScene())
        {
            scene->GetCollisionSystem().Unregister(*this);
        }
    }
}
