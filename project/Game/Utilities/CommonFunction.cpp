#include "CommonFunction.h"
#include "Entity3DCommon.h"
#include "Input.h"
#include "SoundManager.h"

void CommonFunction::UpdateDebugHit(int timer, bool isHit)
{
	if (timer > 0) {
		timer--;

		if (timer <= 0) {
			isHit = false;
		}
	}
}

void CommonFunction::UpdateModelVisuals(Entity3D* model)
{
	auto* camMgr = CameraManager::GetInstance();
	if (!camMgr->GetIsDebug()) {
		Camera* camera = camMgr->GetActiveCamera();

		model->SetCamera(camera);
	}

	model->Update();
}

void CommonFunction::InitCamera()
{
	auto camMgr = CameraManager::GetInstance();
	camMgr->SetActiveCameraByName("MainCamera");
	camMgr->GetCamera("MainCamera")->SetIsLerp(false);
	auto entityCommon = Entity3DCommon::GetInstance();
	entityCommon->SetCameraManager(camMgr);
	entityCommon->SetDebugCamera(camMgr->GetDebugCamera());
	entityCommon->SetDefaultCamera(camMgr->GetActiveCamera());
}
