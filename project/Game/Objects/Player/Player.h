#pragma once
#include "SeekerEngine.h"
#include "Entity3D.h"
#include "Weapon.h"
#include "Effects/DethParticle.h"
#include "UI/HpBar.h"
#include "IPlayerState.h"
#include "IInputStrategy.h"
#include <numbers>
#include "Effects/RollEffect.h"

class Player
{
public:
	void RequestStateChange(std::unique_ptr<IPlayerState> nextState);

	/// <summary>
	/// 初期化処理関数
	/// </summary>
	/// <param name="position">初期位置</param>
	void Init(const Vector3& position);

	void Update();

	// モデルの表示だけ更新
	void UpdateVisuals();

	void Draw();

	void DebugDraw();

	void DrawImGui();

	void SetIsDebugHit();

	// Getter
	Vector3 GetPosition() const { return modelPlayer_->GetTranslate(); }
	const Vector3& GetScrollPosition() const { return scrollPosition_; }
	Vector3 GetRotate() const { return rot_; }
	bool GetIsAlive() const { return isAlive_; }
	Entity3D* GetModel() const { return modelPlayer_.get(); }
	std::vector<std::unique_ptr<Bullet>>& GetBullets() { return weapon_.GetBullets(); }
	Sphere GetSphere() const { return sphere_; }
	bool GetIsConroller() const { return isController_; }
	bool GetIsRoll() const { return isRoll_; }

	// Setter
	void SetPosition(const Vector3& pos) { modelPlayer_->SetTranslate(pos); }
	void SetScrollPosition(const Vector3& position);
	void SetIsAlive(bool isAlive) { isAlive_ = isAlive; }
	void SetAimTarget(const Vector3& target) { aimTarget_ = target; }
	void SetInputStrategy(IInputStrategy* strategy, bool isController);

	void Damage();
	void UpdateAlive();
	bool ApplyDamage();
	int GetHp() const { return hp_; };

	void BeginDeth();
	void UpdateDeth();

private:

	// メンバ関数
	/// <summary>
	/// 移動入力値を返す関数
	/// </summary>
	/// <returns>入力値</returns>
	Vector2 GetMovementInput();

	/// <summary>
	/// 移動の更新処理
	/// </summary>
	void UpdateMovement();
	/// <summary>
	/// 回転の更新処理
	/// </summary>
	/// <param name="input">入力値</param>
	void UpdateRotation(const Vector2& input);
	/// <summary>
	/// 速度の更新処理
	/// </summary>
	/// <param name="input">入力値</param>
	void UpdateVelocity(const Vector2& input);
	/// <summary>
	/// 位置の更新処理
	/// </summary>
	void UpdatePosition();
	/// <summary>
	/// 射撃の更新処理
	/// </summary>
	void UpdateShooting();
	/// <summary>
	/// カメラの更新処理
	/// </summary>
	void UpdateCamera();
	
	void UpdateRoll();

	void UpdateHitEffect();
	void ApplyStateChange();

	std::unique_ptr<IPlayerState> state_;
	std::unique_ptr<IPlayerState> nextState_;

	// モデル
	std::unique_ptr<Entity3D> modelPlayer_;

	// メンバ変数
	// 速度
	Vector2 velocity_ = { 0.0f, 0.0f };
	float speed_ = 1.0f;
	// 加速度
	float acceleration = 0.05f;
	float deceleration = 0.05f;
	// 限界速度
	float maxSpeed = 0.5f;
	// 生存フラグ
	bool isAlive_ = true;
	// 入力方向
	Vector3 rot_ = { 0.0f, 0.0f, 0.0f };
	// 当たり判定
	Sphere sphere_;

	Weapon weapon_;
	DethParticle dethParticle_;

	Vector3 aimTarget_{};
	Vector3 scrollPosition_{};

	bool isController_ = false;

	bool debugIsHit_ = false;
	int debugHitTimer_ = 0;
	static constexpr float deadZone_ = 0.15f;
	static constexpr float maxTitleAngle_ = 0.3f;
	static constexpr float interpolationSpeed_ = 5.0f;

	// 体力
	static constexpr int kMaxHp = 10;
	int hp_ = kMaxHp;
	HpBar hpBar_;

	// ヒットエフェクト
	float hitEffectTimer_ = 0.0f;
	static constexpr float kHitEffectDuration = 0.25f;
	static constexpr float kHitShakeAngle = 0.30f;
	float invincibleTimer_ = 0.0f;
	float invincibleTime_ = 2.0f;

	IInputStrategy* inputStrategy_ = nullptr;

	// ローリング
	RollEffect rollEffect_;
	bool isRoll_ = false;
	float rollSpeed_ = 16.0f;
	static constexpr float radToDeg = 180.0f / std::numbers::pi_v<float>;
	static constexpr float degToRad = std::numbers::pi_v<float> / 180.0f;
	float coolTime_ = 2.0f;
	float coolTimer_ = 0.0f;
};

