#pragma once
#include <cstdint>

namespace CollisionLayer {
	inline constexpr uint32_t None = 0;
	inline constexpr uint32_t Default = 1u << 0;
	inline constexpr uint32_t World = 1u << 1;
	inline constexpr uint32_t Player = 1u << 2;
	inline constexpr uint32_t Enemy = 1u << 3;
	inline constexpr uint32_t PlayerAttack = 1u << 4;
	inline constexpr uint32_t EnemyAttack = 1u << 5;
	inline constexpr uint32_t Item = 1u << 6;
	inline constexpr uint32_t Sensor = 1u << 7;
	// 全ビットを有効にする
	inline constexpr uint32_t All = UINT32_MAX;
}