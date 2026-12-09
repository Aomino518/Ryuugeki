#pragma once
#include <cstdint>
#include <memory>
#include "Entity3D.h"
#include "Sprite.h"
#include "BaseScene.h"
#include "Effects/Fade.h"
#include "Player.h"
#include "EnemyManager.h"
#include "UI/Reticle.h"
#include "KeyboardInput.h"
#include "GamepadInput.h"
#include "Effects/JetEngineParticle.h"
#include <array>
#include "System/GroundScrollSystem.h"
#include "Buildings.h"

class PlayScene : public BaseScene
{
public:
	// 初期化
	void Init() override;

	// 更新
	void Update() override;

	void EditorUpdate() override;

	// 描画
	void Draw() override;

	void Shutdown() override;

	const char* GetSceneName() const override { return "GAMEPLAY"; }

	void DrawImGui() override;

	void OnEnterPlay() override;

	void OnEnterEdit() override;

private:
	// シーンフェーズ
	enum struct ScenePhase {
		FADEIN,
		CAMMOTION,
		MAIN,
		FADEOUT
	};

	// メンバ関数
	void UpdatePlay(); // プレイ中の更新処理
	void UpdatePlayerCamera();
	void LoadSound();
	void LoadCamera();
	void LoadTexture();
	void LoadSprite();
	void LoadModel();
	void InitClass();
	void UpdateTerrain();

	// メンバ変数
	bool isClear = false;
	bool isGameOver = false;
	
	// テクスチャ
	uint32_t texReticle_;
	uint32_t texUiPlayOperate_;
	uint32_t texUiController_;
	uint32_t texUiEkey_;

	// スプライト
	std::unique_ptr<Sprite> sprUiPlayOperate_;
	std::unique_ptr<Sprite> sprUiConroller_;
	std::unique_ptr<Sprite> sprUiEkey_;

	// モデル
	std::unique_ptr<Entity3D> modelSkydome_;
	std::unique_ptr<Entity3D> modelTerrains_;
	std::unique_ptr<Entity3D> modelCity_;

	// シーンフェーズ
	ScenePhase phase_ = ScenePhase::FADEIN;

	// クラス
	Fade fade_;
	std::shared_ptr<Player> player_;
	std::unique_ptr<EnemyManager> enemyMgr_;
	Reticle reticle_;
	GroundScrollSystem scrollSystem_;
	Buildings buildings_;

	bool isController_ = false;

	float cameraX_ = 0.0f;
	float cameraY_ = 0.0f;
	float cameraDeadZone_ = 2.0f;
	float cameraLimit_ = 2.0f;
	static constexpr float cameraDistance_ = 50.0f;

	// Editに入る直前に使っていたゲームカメラ
	int savedGameCameraIndex_ = 0;

	KeyboardInput keyboardInput_;
	GamepadInput gamepadInput_;
	JetEngineParticle jetParticles_[2];

#ifdef _DEBUG
	// ゲーム一時停止
	bool isGameStop_ = false;
#endif
};
