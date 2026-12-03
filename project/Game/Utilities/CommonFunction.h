#pragma once
#include "Entity3D.h"

namespace CommonFunction
{
	/// <summary>
	/// 衝突判定の更新処理
	/// </summary>
	/// <param name="timer">タイマー</param>
	/// <param name="isHit">衝突判定フラグ</param>
	void UpdateDebugHit(int timer, bool isHit);

	/// <summary>
	/// モデル描画の更新処理
	/// </summary>
	/// <param name="object">オブジェクト</param>
	void UpdateModelVisuals(Entity3D* model);

	/// <summary>
	/// カメラの共通初期化
	/// </summary>
	void InitCamera();

};

