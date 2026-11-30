#pragma once
#include "Entity3D.h"
#include <memory>

class Buildings
{
public:
	void Init();

	void Update();

	void Draw();

	void UpdateVisuals();

private:
	std::unique_ptr<Entity3D> ground_highways_[5];
	std::unique_ptr<Entity3D> highways_[2];
	std::unique_ptr<Entity3D> buildings_[25];
};

