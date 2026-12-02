#pragma once

class GameObject;
class Scene;
struct CollisionInfo;

class Component
{
	// 所有者である GameObject だけに _gameObject の設定とライフサイクル呼び出しを許可する。
	// 1. public なセッターやライフサイクル関数による外部からの誤呼び出し・不変条件の破壊を防ぐため
	// 2. 多数の派生クラスを作る Component で、コンストラクタ引数に GameObject* を毎回引き回す定型文をなくすため
	friend class GameObject;

public:
	Component() = default;
	virtual ~Component() = default;
	Component(const Component&) = delete;
	Component& operator=(const Component&) = delete;
	Component(Component&&) = delete;
	Component& operator=(Component&&) = delete;

	void SetActive(bool isActive);
	bool IsActive() const;
	void Destroy();

	GameObject* GetGameObject() const { return _gameObject; };

protected:
	virtual void Start() {};
	virtual void Update(float deltaTime) {};
	virtual void OnDestroy() {};
	// ゲームオブジェクトにアタッチされた直後に所有者（GameObjectやScene）
	// にアクセスできる状態で初期セットアップを行うため。
	// コンストラクタだと_gameObjectがセットされていなくてnullptrなのでだめ
	// Startだと遅すぎる
	virtual void OnAttach() {};
	virtual void OnCollistion(const CollisionInfo& info) {};

	// Componentがシーン経由でシーンに紐づく公開APIにアクセスするために用意
	// オブジェクトの生成やレンダラーシステムなどのAPI
	// ※シーン固有のマネージャーはオブジェクトにアタッチする方式にするのでシーンの公開APIにしないことを注意
	Scene* GetScene() const;

private:
	GameObject* _gameObject = nullptr;
	bool _isActive = true;
};