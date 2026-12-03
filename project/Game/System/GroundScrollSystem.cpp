#include "GroundScrollSystem.h"
#include "ModelManager.h"
#include "CameraManager.h"
#include "Editor.h"
#include "ImGuiUtils.h"

void GroundScrollSystem::Init()
{
	ModelManager::GetInstance()->LoadModel("ground.obj");
	int index = 0;
	for (auto& ground : models_) {
		ground = std::make_unique<Entity3D>();
		ground->Init();
		ground->SetModel("ground");
		Editor::GetInstance()->RegisterModel("ground" + std::to_string(index++), ground.get());
	}
}

void GroundScrollSystem::Update(float posZ)
{
	for (auto& ground : models_) {
		Vector3 groundPos = ground->GetTranslate();
		const float distance = posZ - groundPos.z;

		// Playerが地面の中心から一定距離先に進んだら移動
		if (distance >= collectDistance_) {
			groundPos.z += areaLength_ * 2.0f;
		}

		ground->SetTranslate(groundPos);
	}
	UpdateVisuals();
}

void GroundScrollSystem::Draw()
{
	for (auto& ground : models_) {
		ground->Draw();
	}
}

void GroundScrollSystem::UpdateVisuals()
{
	for (auto& ground : models_) {
		if (!CameraManager::GetInstance()->GetIsDebug()) {
			auto* camera = CameraManager::GetInstance()->GetActiveCamera();
			ground->SetCamera(camera);
		}
		ground->Update();
	}
}

// デバッグ表示
void GroundScrollSystem::DrawImGui()
{
#ifdef USE_IMGUI
	int index = 0;
	ImGui::Begin("GroundStatus");
	for (auto& ground : models_) {
		Vector3 groundPos = ground->GetTranslate();
		ImGui::Text("ground%d", index++);
		ImGuiUtils::DrawTranslate3D(groundPos);
	}
	ImGui::End();
#endif
}
