#include "RollEffect.h"
#include "CameraManager.h"
#include "EmitterManager.h"
#include "ParticleEmitter.h"
#include "ParticleManager.h"
#include "TextureManager.h"
#include "Editor.h"
#include "Vector3.h"

void RollEffect::Init(const std::string& name)
{
	name_ = name;
	ParticleManager* particleMgr = ParticleManager::GetInstance();
	EmitterManager* emitterMgr = EmitterManager::GetInstance();

	texId_ = TextureManager::GetInstance()->Load("resources/sprites/gradationLine.png");
	particleMgr->CreateParticleGroup(name_, texId_);

	// パーティクル設定
	emitterMgr->CreateEmitter(name_, config_, 5);
	particleMgr->SetUseBillboard(name_, true);
	particleMgr->SetBlendMode(name_, BlendMode::kBlendModeAdd);
	particleMgr->SetModelType(name_, ParticleModelType::Ring);
	Editor::GetInstance()->RegisterParticle(name_);
}

void RollEffect::Update(const Vector3& position)
{
	Vector3 pos = position;
	EmitterManager::GetInstance()->GetEmitter(name_)->SetTranslate(pos);
}

void RollEffect::Draw()
{
	ParticleManager::GetInstance()->Draw();
}

void RollEffect::Unload()
{
	EmitterManager::GetInstance()->RemoveEmitter(name_);
	ParticleManager::GetInstance()->RemoveParticleGroup(name_);
}

void RollEffect::Emit()
{
	EmitterManager::GetInstance()->GetEmitter(name_)->EmitOnce();
}
