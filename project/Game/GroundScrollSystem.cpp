#include "GroundScrollSystem.h"
#include "ModelManager.h"
#include "CameraManager.h"
#include "Editor.h"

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

void GroundScrollSystem::Update()
{
	for (auto& ground : models_) {
		if (!CameraManager::GetInstance()->GetIsDebug()) {
			auto* camera = CameraManager::GetInstance()->GetActiveCamera();
			ground->SetCamera(camera);
		}
		ground->Update();
	}
}

void GroundScrollSystem::Draw()
{
	for (auto& ground : models_) {
		ground->Draw();
	}
}
