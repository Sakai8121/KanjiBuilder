#pragma once
#include <functional>
#include <memory>
#include <typeindex> // std::type_index（型情報をmapのキーにするための包み）
#include <unordered_map>
#include <utility>
#include <vector>

class EventBus;

// 破棄されると自動で購読を解除する
class Subscription
{
public:
	Subscription() = default;
	Subscription(EventBus* bus, unsigned int id) : _bus(bus), _id(id) {}
	~Subscription() { Reset(); }

	// メモ：noexceptをつける意味
	// std::vectorは、容量が足りないと要素を新しい場所へ移す。
	// ムーブが途中で例外を投げると、元にも新しい側にも中途半端に残る。
	// そのためコピーできる型では、ムーブがnoexceptでなければコピーが選ばれる。
	// Subscriptionはコピーできないので、実質は意図を示す定石
	Subscription(Subscription&& other) noexcept
		: _bus(std::exchange(other._bus, nullptr)), _id(std::exchange(other._id, 0)) {
	}

	Subscription& operator=(Subscription&& other) noexcept
	{
		if (this != &other)
		{
			Reset(); // 今の購読を先に解除
			_bus = std::exchange(other._bus, nullptr);
			_id = std::exchange(other._id, 0);
		}
		return *this;
	}

	void Reset();

private:
	EventBus* _bus = nullptr;
	unsigned int _id = 0;
};

class EventBus final
{
public:
	EventBus() = default;
	// コピーとムーブを禁止（Subscriptionがアドレスを覚えているため）
	EventBus(const EventBus&) = delete;
	EventBus& operator=(const EventBus&) = delete;
	EventBus(EventBus&&) = delete;
	EventBus& operator=(EventBus&&) = delete;

	// E はイベントの型。使い方: Subscribe<EnemyDied>(関数)
    // [[nodiscard]]: 戻り値を捨てると警告（捨てると即解除されるため）
	template<class E>
	[[nodiscard]] Subscription Subscribe(std::function<void(const E&)> callback)
	{
		auto entry = std::make_shared<Entry>();
		entry->id = ++_nextId;
		entry->callback = [callback = std::move(callback)](const void* event)
			{
				// 型を隠した void* を、元の型に戻して呼ぶ（型消去）
				// const void* は型情報を失うため、本来は注意が必要。
				// ここでは typeid(E) のキーに登録した関数を、同じ E の Publish からしか
				// 呼ばないので安全。この対応を崩さないこと。
				callback(*static_cast<const E*>(event));
			};
		// typeid(E): 型Eを見分ける情報（std::type_info）を返す。
		// std::type_infoはコピーできないので、キーのstd::type_indexに自動変換される
		_subscribers[typeid(E)].push_back(entry);
		return Subscription(this, entry->id);
	}

	// その場で全購読者を呼ぶ
	template<class E>
	void Publish(const E& event)
	{
		// Eは渡した式の宣言上の型で決まる（派生型を基底の参照で渡すと基底扱い）
		const auto it = _subscribers.find(typeid(E));
		if (it == _subscribers.end()) return;

		const auto snapshot = it->second; // 通知中の購読・解除に備えてコピー
		for (const auto& entry : snapshot)
		{
			if (entry->alive) entry->callback(&event);
		}
	}

	void Unsubscribe(unsigned int id)
	{
		for (auto& [type, list] : _subscribers)
		{
			std::erase_if(list, [id](const auto& entry)
				{
					if (entry->id != id) return false;
					entry->alive = false; // コピー側からも呼ばれないようにする
					return true;
				});
		}
	}

private:
	// 内部でしか使わない、購読1件分のデータ
	struct Entry
	{
		unsigned int id = 0;
		std::function<void(const void*)> callback;
		bool alive = true;
	};

	// イベントの型ごとの購読者リスト
	std::unordered_map<std::type_index, std::vector<std::shared_ptr<Entry>>> _subscribers;
	unsigned int _nextId = 0;
};

inline void Subscription::Reset()
{
	if (_bus) _bus->Unsubscribe(_id);
	_bus = nullptr;
	_id = 0;
}