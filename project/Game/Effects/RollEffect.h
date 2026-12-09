#pragma once
#include "Vector3.h"
#include <string>
#include "CreateResorceUtils.h"

class RollEffect
{
public:
	void Init(const std::string& name);

	void Update(const Vector3& position);

	void Draw();

	void Unload();

	void Emit();

private:
	uint32_t texId_;
	std::string name_;
	ParticleConfig config_;
};

