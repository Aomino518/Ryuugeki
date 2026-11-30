#pragma once
#include <cstdint>
#include <variant>
#include "Vector3.h"

struct SphereShape {
	float radius = 1.0f;
};

struct BoxShape {
	Vector3 halfExtents = { 0.5f, 0.5f, 0.5f };
};

using ColliderShape = std::variant<SphereShape, BoxShape>;

struct WorldSphere {
	Vector3 center;
	float radius;
};

struct WorldAABB {
	Vector3 min;
	Vector3 max;
};

using WorldColliderShape = std::variant<WorldSphere, WorldAABB>;

struct Collider {
	Vector3 localCenter = { 0.0f, 0.0f, 0.0f };
	ColliderShape shape = SphereShape{};
	bool enabled = true;
	uint32_t layer = 0;
	WorldColliderShape worldShape = WorldSphere{};
};

// 戻り値の共通化
struct CollisionResult {
	bool hit = false;
	// AをBから押し出す方向
	Vector3 normal = { 0.0f, 0.0f, 0.0f };
	// めり込んでいる深さ
	float penetration = 0.0f;
};