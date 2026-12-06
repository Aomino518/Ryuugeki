#include "DebugCamera.h"
#include "Input.h"

void DebugCamera::Initialize()
{
	matRot_ = MakeIdentity4x4();
}

void DebugCamera::Update()
{
	// マウスの現在地の取得
	POINT mousePos;

	GetCursorPos(&mousePos);
	ScreenToClient(GetActiveWindow(), &mousePos);

	// マウス右ボタンが押されているか
	if (GetAsyncKeyState(VK_RBUTTON) & 0x8000) {
		if (isRightDrag_) {
			float sensitivity = 0.005f;
			// マウスの差分から回転角計算
			float rotateYaw = static_cast<float>(mousePos.x - preMousePos_.x) * sensitivity;
			float rotatePitch = static_cast<float>(mousePos.y - preMousePos_.y) * sensitivity;

			Matrix4x4 matRotDelta = MakeIdentity4x4();
			matRotDelta *= MakeRotateYMatrix(rotateYaw);
			matRotDelta *= MakeRotateXMatrix(rotatePitch);
			// 累積回転行列に合成
			matRot_ = Multiply(matRotDelta, matRot_);
		}
		isRightDrag_ = true;
	}
	else {
		isRightDrag_ = false;
	}

	preMousePos_ = mousePos;
	move_ = { 0, 0, 0 };

	if (Input::GetInstance()->IsPress(DIK_LSHIFT)) {
		speed_ = 10.0f;
	} else {
		speed_ = 1.0f;
	}

	MoveInput(Input::GetInstance()->IsPress(DIK_W), Vector3{ 0.0f, 0.0f, speed_ });
	MoveInput(Input::GetInstance()->IsPress(DIK_S), Vector3{ 0.0f, 0.0f, -speed_ });
	MoveInput(Input::GetInstance()->IsPress(DIK_D), Vector3{ speed_, 0.0f, 0.0f });
	MoveInput(Input::GetInstance()->IsPress(DIK_A), Vector3{ -speed_, 0.0f, 0.0f });
	MoveInput(Input::GetInstance()->IsPress(DIK_E), Vector3{ 0.0f, speed_, 0.0f });
	MoveInput(Input::GetInstance()->IsPress(DIK_Q), Vector3{ 0.0f, -speed_, 1.0f });

	// 移動行列
	Matrix4x4 matTrans = MakeTranslateMatrix(translate_);

	// ワールド行列
	Matrix4x4 matWorld = Multiply(matRot_, matTrans);

	viewMatrix_ = Inverse(matWorld);
	projectionMatrix_ = MakePerspectiveFovMatrix(0.45f, float(Application::GetWidth()) / float(Application::GetHeight()), 0.1f, 100.0f);
	viewProjectionMatrix_ = Multiply(viewMatrix_, projectionMatrix_);
}

Matrix4x4 DebugCamera::GetBillboardMatrix() {
	Matrix4x4 invView = Inverse(viewMatrix_);

	// 平行移動は不要なので0.0fに
	invView.m[3][0] = 0.0f;
	invView.m[3][1] = 0.0f;
	invView.m[3][2] = 0.0f;

	return invView;
}

void DebugCamera::MoveInput(bool input, const Vector3& speed)
{
	if (input) {
		move_ = speed;
		move_ = TransformNormal(move_, matRot_);
		translate_ = translate_ + move_;
	}
}