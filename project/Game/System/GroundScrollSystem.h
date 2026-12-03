#pragma once
#include "Entity3D.h"
#include <memory>

class GroundScrollSystem
{
public:
	void Init();

	void Update(float posZ);

	void Draw();

	void UpdateVisuals();

	void DrawImGui();

private:
	std::unique_ptr<Entity3D> models_[2];
	float areaLength_ = 2000.0f;
	float collectDistance_ = areaLength_;
};