#include "Game/Common/HealthComponent.h"
#include <algorithm>
#include <cassert>
#include <utility>

HealthComponent::HealthComponent(int maxHealth)
	: _maxHealth(maxHealth), _currentHealth(maxHealth)
{
	assert(maxHealth > 0);
}

void HealthComponent::ChangeHealth(int delta)
{
	SetHealth(_currentHealth + delta); // 判定はSetHealthにまとめる
}

void HealthComponent::SetHealth(int newHealth)
{
	// 通知中に変更すると、受け手に届く順番と値が崩れるので禁止
	assert(!_isNotifying);

	if (IsDead()) return;

	const int clamped = std::clamp(newHealth, 0, _maxHealth);
	if (clamped == _currentHealth) return; // 変化がなければ通知しない

	_currentHealth = clamped; // 通知より先に状態を確定する
	NotifyHealthChanged();
}

void HealthComponent::AddOnHealthChanged(HealthChangedCallback callback)
{
	_onHealthChangedCallbacks.push_back(std::move(callback));
}

void HealthComponent::NotifyHealthChanged()
{
	_isNotifying = true;

	// 通知中に追加された分は、次回から呼ぶ
	const size_t count = _onHealthChangedCallbacks.size();
	for (size_t i = 0; i < count; ++i)
	{
		// 通知中の追加でvectorが引っ越しても壊れないようにコピーする
		const HealthChangedCallback callback = _onHealthChangedCallbacks[i];
		callback(_currentHealth, _maxHealth);
	}

	_isNotifying = false;
}