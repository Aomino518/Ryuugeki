#include "Buildings.h"
#include "ModelManager.h"
#include "Editor.h"

void Buildings::Init()
{
	ModelManager::GetInstance()->LoadModel("ground_highway.obj");
	ModelManager::GetInstance()->LoadModel("highway.obj");
	ModelManager::GetInstance()->LoadModel("building.obj");
	int index = 0;
	for (auto& ground_highway : ground_highways_) {
		ground_highway = std::make_unique<Entity3D>();
		ground_highway->Init();
		ground_highway->SetModel("ground_highway");
		Editor::GetInstance()->RegisterModel("ground_highway" + std::to_string(index++), ground_highway.get());
	}

	index = 0;
	for (auto& highway : highways_) {
		highway = std::make_unique<Entity3D>();
		highway->Init();
		highway->SetModel("highway");
		Editor::GetInstance()->RegisterModel("highway" + std::to_string(index++), highway.get());
	}

	index = 0;
	for (auto& building : buildings_) {
		building = std::make_unique<Entity3D>();
		building->Init();
		building->SetModel("building");
		Editor::GetInstance()->RegisterModel("building" + std::to_string(index++), building.get());
	}
}

void Buildings::Update()
{
	UpdateVisuals();
}

void Buildings::Draw()
{
	for (auto& ground_highway : ground_highways_) {
		ground_highway->Draw();
	}

	for (auto& highway : highways_) {
		highway->Draw();
	}

	for (auto& building : buildings_) {
		building->Draw();
	}
}

void Buildings::UpdateVisuals()
{
	for (auto& ground_highway : ground_highways_) {
		if (!CameraManager::GetInstance()->GetIsDebug()) {
			auto* camera = CameraManager::GetInstance()->GetActiveCamera();
			ground_highway->SetCamera(camera);
		}
		ground_highway->Update();
	}

	for (auto& highway : highways_) {
		if (!CameraManager::GetInstance()->GetIsDebug()) {
			auto* camera = CameraManager::GetInstance()->GetActiveCamera();
			highway->SetCamera(camera);
		}
		highway->Update();
	}

	for (auto& building : buildings_) {
		if (!CameraManager::GetInstance()->GetIsDebug()) {
			auto* camera = CameraManager::GetInstance()->GetActiveCamera();
			building->SetCamera(camera);
		}
		building->Update();
	}
}
