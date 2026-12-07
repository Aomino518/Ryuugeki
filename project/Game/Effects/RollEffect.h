#pragma once
#include "Vector3.h"
#include <string>

class RollEffect
{
public:
	void Init(const std::string& name);

	void Update(const Vector3& position);

	void Draw();

	void Unload();

private:
	uint32_t texId_;
	std::string name_;
};

