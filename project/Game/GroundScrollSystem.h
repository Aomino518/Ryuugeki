#pragma once
#include "Entity3D.h"
#include <cstdint>
#include <memory>

class GroundScrollSystem
{
public:
	void Init();

	void Update();

	void Draw();

private:
	std::unique_ptr<Entity3D> models_[2];
};