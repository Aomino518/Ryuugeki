#include "PlayScene.h"
#include "SceneIncludes.h"
#include "MathFunc.h"

void PlayScene::Init()
{
	Logger::Write("現在シーンPlayScene");
	LoadSound();
	LoadCamera();
	LoadTexture();
	LoadSprite();
	LoadModel();
	InitClass();
	jetParticles_[0].Init("jetLeft");
	jetParticles_[1].Init("jetRight");
	ImGuiManager::GetInstance()->LoadScenesJson();
	auto camMgr = CameraManager::GetInstance();
	std::string error;
	camMgr->CreateCamera("Camera1");
	camMgr->SetActiveCameraByName("Camera1");
	if (!camMgr->LoadCameraFile(
		"resources/json/cameras/startPlayScene.json", error)) {
		Logger::Write(Logger::LogLevel::Warning, "カメラ設定の読み込みに失敗しました: " + error);
	}
	// フェード中から演出の開始位置を表示し、移動はフェード終了後に始める。
	auto* startCamera = camMgr->GetCamera("Camera1");
	startCamera->SetTranslate(startCamera->GetStartPos());
	startCamera->SetRotate(startCamera->GetStartRot());
	startCamera->SetIsLerp(false);
	startCamera->Update();
	Entity3DCommon::GetInstance()->SetDefaultCamera(startCamera);

	phase_ = ScenePhase::FADEIN;
	fade_.Start(Fade::Status::FadeIn, 1.0f);
	player_->SetInputStrategy(&keyboardInput_, false);
}

void PlayScene::Update()
{
	auto camMgr = CameraManager::GetInstance();
	/*-- 更新処理 --*/
	auto soundMgr = SoundManager::GetInstance();
	/*-- 更新処理 --*/
	switch (phase_) {
	case ScenePhase::FADEIN:
		if (fade_.IsFinished()) {
			camMgr->GetCamera("Camera1")->StartLerp();
			phase_ = ScenePhase::CAMMOTION;
		}
		break;
	case ScenePhase::CAMMOTION:
		if (camMgr->GetCamera("Camera1")->GetIsLerpEnd()) {
			camMgr->SetActiveCameraByName("MainCamera");
			phase_ = ScenePhase::MAIN;
		}

		break;
	case ScenePhase::MAIN:
		UpdatePlay();
		break;
	case ScenePhase::FADEOUT:
		if (fade_.IsFinished()) {
			if (isClear) {
				soundMgr->StopBGM();
				SceneManager::GetInstance()->ChangeScene("CLEAR");
			} else if (isGameOver) {
				soundMgr->StopBGM();
				SceneManager::GetInstance()->ChangeScene("GAMEOVER");
			}
		}
		break;
	}

#ifdef _DEBUG
	if (Input::GetInstance()->IsPress(DIK_1)) {
		isGameStop_ = !isGameStop_;
	}

	if (isGameStop_) {
		enemyMgr_->SetIsMoveStop(true);
	} else {
		enemyMgr_->SetIsMoveStop(false);
	}
#endif
	reticle_.Update(player_->GetPosition(), enemyMgr_->GetEnemies());
	player_->SetAimTarget(reticle_.GetAimTarget());
	auto* input = Input::GetInstance();

	// GamepadInput内のデッドゾーン適用後の値
	const Vector2 stick = gamepadInput_.GetMoveDirection();

	const bool gamepadUsed = 
		stick.x != 0.0f || 
		stick.y != 0.0f || 
		input->GetXbRightTrigger() > 0.1f ||
		input->IsXbBtnPress(XINPUT_GAMEPAD_B);

	const bool keyboardUsed =
		input->IsPress(DIK_W) ||
		input->IsPress(DIK_A) ||
		input->IsPress(DIK_S) ||
		input->IsPress(DIK_D) ||
		input->IsPress(DIK_E) ||
		input->IsPress(DIK_SPACE);

	if (gamepadUsed) {
		player_->SetInputStrategy(&gamepadInput_, true);
	} else if (keyboardUsed) {
		player_->SetInputStrategy(&keyboardInput_, false);
	}

	player_->Update();
	UpdatePlayerCamera();

	isController_ = player_->GetIsConroller();

	// スカイドームをカメラを中心に追従
	auto skyDomePos = camMgr->GetIsDebug() ? camMgr->GetDebugCamera()->GetTranslate() : camMgr->GetActiveCamera()->GetTranslate();
	modelSkydome_->SetTranslate(skyDomePos);
	enemyMgr_->Update();

	// モデルの更新処理
	if (!camMgr->GetIsDebug()) {
		Camera* camera = camMgr->GetActiveCamera();

		modelSkydome_->SetCamera(camera);
	}
	modelSkydome_->Update();

	Vector3 playerPos = player_->GetPosition();
	Vector3 jetLeftOffSet = { 0.5f, 0.0f, -3.5f };
	Vector3 jetRightOffSet = { -0.5f, 0.0f, -3.5f };
	jetParticles_[0].SetOffset(jetLeftOffSet);
	jetParticles_[1].SetOffset(jetRightOffSet);
	for (auto& jetParticle : jetParticles_) {
		jetParticle.Update(playerPos);
	}
	EmitterManager::GetInstance()->Update();
	ParticleManager::GetInstance()->Update(CameraManager::GetInstance());

	scrollSystem_.Update(playerPos.z);
	buildings_.Update();
	UpdateTerrain();

	// スプライトの更新処理
	sprUiPlayOperate_->Update();
	sprUiConroller_->Update();
	sprUiEkey_->Update();
	fade_.Update();
}

void PlayScene::EditorUpdate()
{
	auto* camMgr = CameraManager::GetInstance();
	if (!camMgr->GetIsDebug()) {
		modelSkydome_->SetCamera(camMgr->GetActiveCamera());
	}
	// 背景モデルの座標・描画用行列を更新
	modelSkydome_->Update();
	UpdateTerrain();
	enemyMgr_->UpdateVisuals();

	player_->UpdateVisuals();
	scrollSystem_.UpdateVisuals();
	buildings_.UpdateVisuals();

	// UIの編集内容を反映
	sprUiPlayOperate_->Update();
	sprUiConroller_->Update();
	sprUiEkey_->Update();

	ParticleManager::GetInstance()->UpdateVisuals(
		CameraManager::GetInstance()
	);
}

void PlayScene::Draw()
{
	/*-- 描画処理 --*/
	// Model
	modelSkydome_->Draw();
	modelCity_->Draw();
	scrollSystem_.Draw();
	buildings_.Draw();
	player_->Draw();
	enemyMgr_->Draw();
	for (auto& jetParticle : jetParticles_) {
		jetParticle.Draw();
	}

	player_->DebugDraw();
	enemyMgr_->DebugDraw();
	DebugDraw::Draw();

	// Sprite
	enemyMgr_->DrawRushWarning();

	if (phase_ == ScenePhase::MAIN) {
		reticle_.Draw();
	}

	if (!isController_) {
		sprUiPlayOperate_->Draw();
		sprUiEkey_->Draw();
	} else {
		sprUiConroller_->Draw();
	}

	fade_.Draw();
}

void PlayScene::Shutdown()
{
	auto soundMgr = SoundManager::GetInstance();
	auto* sound = SoundManager::GetInstance();
	sound->StopBGM();
	sound->StopSE();
	soundMgr->Unload("bgm_play");
	CameraManager::GetInstance()->RemoveCamera("Camera1");
	Editor::GetInstance()->Clear();
	EmitterManager::GetInstance()->RemoveEmitter("HitEffect");
	ParticleManager::GetInstance()->RemoveParticleGroup("HitEffect");
	for (auto& jetParticle : jetParticles_) {
		jetParticle.Unload();
	}
}

void PlayScene::DrawImGui()
{
#ifdef USE_IMGUI
	reticle_.DrawImGui(player_->GetPosition());
	enemyMgr_->DrawImGui();
	player_->DrawImGui();
	scrollSystem_.DrawImGui();
#endif
}

void PlayScene::OnEnterPlay()
{
	auto* camMgr = CameraManager::GetInstance();
	camMgr->SetActiveCamera(false, savedGameCameraIndex_);

	// 行列のみ更新、演出の時間は進めない
	if (auto* camera = camMgr->GetActiveCamera()) {
		camera->Update();
	}

	SoundManager::GetInstance()->PlayBGM("bgm_play");
}

void PlayScene::OnEnterEdit()
{
	auto* camMgr = CameraManager::GetInstance();
	// 元のゲームカメラの番号を保存
	savedGameCameraIndex_ = camMgr->GetActtiveCamIndex();

	auto* gameCamera = camMgr->GetActiveCamera();
	auto* debugCamera = camMgr->GetDebugCamera();

	if (gameCamera && debugCamera) {
		// ゲームカメラの位置と向きから編集開始
		auto translate = gameCamera->GetTranslate();
		auto matRot = MakeAffineMatrix(
			Vector3{ 1.0f, 1.0f, 1.0f },
			gameCamera->GetRotate(),
			Vector3{ 0.0f, 0.0f, 0.0f });
		debugCamera->SetTranslate(translate);
		debugCamera->SetMatRot(matRot);

		// 前回の右ドラッグ状態を持ち越さない
		debugCamera->SetIsRightDrag(false);
	}

	camMgr->SetActiveCamera(true, savedGameCameraIndex_);

	if (debugCamera) {
		debugCamera->Update();
	}
}

void PlayScene::UpdatePlay()
{
	if (enemyMgr_->GetIsFinished()) {
		isClear = true;
		fade_.Start(Fade::Status::FadeOut, 1.0f);
		phase_ = ScenePhase::FADEOUT;
	}

	if (!player_->GetIsAlive()) {
		isGameOver = true;
		fade_.Start(Fade::Status::FadeOut, 1.0f);
		phase_ = ScenePhase::FADEOUT;
	}
}

void PlayScene::UpdatePlayerCamera()
{
	auto camMgr = CameraManager::GetInstance();

	// カメラスクロール
	const Vector3 playerPos = player_->GetPosition();
	const float playerX = playerPos.x;
	const float offsetX = playerX - cameraX_;

	if (offsetX > cameraDeadZone_) {
		cameraX_ = playerX - cameraDeadZone_;
	} else if (offsetX < -cameraDeadZone_) {
		cameraX_ = playerX + cameraDeadZone_;
	}

	const float playerY = playerPos.y;
	const float offsetY = playerY - cameraY_;

	if (offsetY > cameraDeadZone_) {
		cameraY_ = playerY - cameraDeadZone_;
	} else if (offsetY < -cameraDeadZone_) {
		cameraY_ = playerY + cameraDeadZone_;
	}

	const Vector3 scrollPos = player_->GetScrollPosition();
	cameraX_ = std::clamp(cameraX_, scrollPos.x - cameraLimit_, scrollPos.x + cameraLimit_);
	cameraY_ = std::clamp(cameraY_, scrollPos.y - cameraLimit_, scrollPos.y + cameraLimit_);

	// 上下左右は既存のスクロール範囲を保ち、奥行きはプレイヤーからの距離を保つ。
	Camera* mainCamera = camMgr->GetCamera("MainCamera");
	Vector3 camPos = playerPos;
	camPos.x = cameraX_;
	camPos.y = cameraY_;
	camPos.z -= cameraDistance_;
	mainCamera->SetTranslate(camPos);
	camMgr->Update(SceneManager::GetInstance()->IsPlaying());
}

void PlayScene::LoadSound()
{
	auto soundMgr = SoundManager::GetInstance();
	soundMgr->Load("bgm_play", "bgm_play.wav");
	SoundManager::GetInstance()->PlayBGM("bgm_play");
}

void PlayScene::LoadCamera()
{
	auto camMgr = CameraManager::GetInstance();
	auto entityCommon = Entity3DCommon::GetInstance();
	entityCommon->SetCameraManager(camMgr);
	entityCommon->SetDebugCamera(camMgr->GetDebugCamera());
	entityCommon->SetDefaultCamera(camMgr->GetActiveCamera());

	// カメラの初期位置設定
	auto camera = camMgr->GetCamera("MainCamera");
	Vector3 camPos = { 0.0f, 0.0f, -60.0f };
	Vector3 camRot = { 0.0f, 0.0f, 0.0f };
	camera->SetTranslate(camPos);
	camera->SetRotate(camRot);
}

void PlayScene::LoadTexture()
{
	auto texMgr = TextureManager::GetInstance();
	texReticle_ = texMgr->Load("resources/sprites/ui_reticle.png");
	texUiPlayOperate_ = texMgr->Load("resources/sprites/ui_play_operate.png");
	texUiController_ = texMgr->Load("resources/sprites/controllerPlayScene.png");
	texUiEkey_ = texMgr->Load("resources/sprites/ui_ekey.png");
}

void PlayScene::LoadSprite()
{
	sprUiPlayOperate_ = std::make_unique<Sprite>();
	sprUiPlayOperate_->Init();
	sprUiPlayOperate_->Create(texUiPlayOperate_, { 845.0f, 668.0f }, Color::WHITE);
	Editor::GetInstance()->RegisterSprite("sprUiPlayOperate", sprUiPlayOperate_.get());

	sprUiConroller_ = std::make_unique<Sprite>();
	sprUiConroller_->Init();
	sprUiConroller_->Create(texUiController_, { 845.0f, 668.0f }, Color::WHITE);
	Editor::GetInstance()->RegisterSprite("sprUiConroller", sprUiConroller_.get());

	sprUiEkey_ = std::make_unique<Sprite>();
	sprUiEkey_->CreateRegisteredSprite("sprUiEkey", sprUiEkey_.get(), texUiEkey_, Vector2{ 0.0f, 0.0f }, Color::WHITE);
}

void PlayScene::LoadModel()
{
	auto modelMgr = ModelManager::GetInstance();
	modelMgr->LoadModel("bullet.obj");
	modelMgr->LoadModel("enemy.obj");
	modelMgr->LoadModel("boss.obj");
	modelMgr->LoadModel("city.obj");

	modelSkydome_ = std::make_unique<Entity3D>();
	modelSkydome_->Init();
	modelSkydome_->SetModel("skydome");
	modelSkydome_->SetPicked(false);
	modelSkydome_->SetIsLighting(false);
	Editor::GetInstance()->RegisterModel("skydome", modelSkydome_.get());

	modelCity_ = std::make_unique<Entity3D>();
	modelCity_->Init();
	modelCity_->SetModel("city");
	modelCity_->SetTranslate(Vector3{ 0.0f, -20.0f, 0.0f });
	Editor::GetInstance()->RegisterModel("city", modelCity_.get());
}

void PlayScene::InitClass()
{
	player_ = std::make_shared<Player>();
	player_->Init(Vector3{ 0.0f, 0.0f, -10.0f });

	enemyMgr_ = std::make_unique<EnemyManager>();
	enemyMgr_->Init(player_);

	reticle_.Init();

	scrollSystem_.Init();
	buildings_.Init();

	fade_.Init();
	fade_.Start(Fade::Status::FadeIn, 1.0f);
}

void PlayScene::UpdateTerrain()
{
	auto* cameraManager = CameraManager::GetInstance();
	auto* camera = cameraManager->GetActiveCamera();

	if (camera) {
		modelCity_->SetCamera(camera);
	}
	modelCity_->Update();
}
