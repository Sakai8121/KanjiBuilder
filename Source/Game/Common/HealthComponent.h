#pragma once
#include "Core/Component.h"
#include <functional>
#include <vector>

// 0になった後は回復しない
class HealthComponent final : public Component
{
public:
	using HealthChangedCallback = std::function<void(int currentHealth, int maxHealth)>;

	explicit HealthComponent(int maxHealth);

	void ChangeHealth(int delta);   // 負の値でダメージ、正の値で回復
	void SetHealth(int newHealth);

	int GetCurrentHealth() const { return _currentHealth; }
	int GetMaxHealth() const { return _maxHealth; }
	bool IsDead() const { return _currentHealth == 0; }

	// HPが実際に変化したときだけ呼ばれる。
	// 【注意】解除する手段はない。登録できるのは、このコンポーネントと
	// 同じかそれ以上に長生きする相手（同じGameObjectのコンポーネントなど）だけ。
	// 先に消える相手の登録が必要になったら、IDで解除する仕組みを作る。
	void AddOnHealthChanged(HealthChangedCallback callback);

private:
	void NotifyHealthChanged();

	int _maxHealth;
	int _currentHealth;
	bool _isNotifying = false; // 通知中のHP変更を検出する

	std::vector<HealthChangedCallback> _onHealthChangedCallbacks;
};