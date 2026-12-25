#include "Camera.h"

#include "../../DirectX/Heap.h"

#include "../../Input/input.h"

// カメラの角度上限
constexpr float LIMIT = DirectX::XMConvertToRadians(70.0f);

/// <summary>
/// カメラ作成
/// </summary>
/// <param name="dxgiDevice">>DXGIデバイス参照</param>
/// <returns>作成功 ? true : false </returns>
[[nodiscard]] bool Camera::Create(const DXGIDevice& dxgiDevice) noexcept {
	//定数バッファー作成
	if (!constant.CreateConstance(dxgiDevice, sizeof(CameraData))) {
		assert(false && "定数バッファー作成_失敗");
		return false;
	}
	return true;
}

/// <summary>
/// 座標等の設定
/// </summary>
/// <param name="r">ターゲットとの距離</param>
/// <param name="window">ウィンドウの参照</param>
void Camera::Set(const float r, const Window& window) noexcept {
	radius = r;
	const auto size = window.GetSize();

	proj = DirectX::XMMatrixPerspectiveFovLH(
		DirectX::XM_PIDIV4,			// 視野角
		static_cast<float>(size.first) / static_cast<float>(size.second),   // アスペクト比
		1.0f,						// ニアクリップ
		50.0f						// ファークリップ
	);
}

/// <summary>
/// 更新
/// </summary>
/// <param name="targetPos">注目点</param>
void Camera::Update(const DirectX::XMFLOAT3 targetPos) noexcept {
	
	auto move = Input::Ins().GetMouseMove();
	yaw += move.at(0) * 0.01f;
	pitch += move.at(1) * -0.01f;

	if (pitch > LIMIT) pitch = LIMIT;
	if (pitch < -LIMIT) pitch = -LIMIT;

	DirectX::XMVECTOR target = DirectX::XMLoadFloat3(&targetPos);

	DirectX::XMFLOAT3 t = { 0, 10, 0 };
	target = DirectX::XMLoadFloat3(&t);

	auto cosPitch = cosf(pitch);
	auto sinPitch = sinf(pitch);
	auto cosYaw = cosf(yaw);
	auto sinYaw = sinf(yaw);


	if (Input::Ins().PressKey('E')) {
		radius -= 0.1f;
	}	
	if (Input::Ins().PressKey('Q')) {
		radius += 0.1f;
	}

	DirectX::XMVECTOR cameraOffset = DirectX::XMVectorSet(
		radius * cosPitch * sinYaw,	//X
		radius * sinPitch,			//Y
		radius * cosPitch * cosYaw,	//Z
		0.0f
	);

	DirectX::XMVECTOR pos = DirectX::XMVectorAdd(target, cameraOffset);
	DirectX::XMVECTOR up = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

	//ビューの計算
	view = DirectX::XMMatrixLookAtLH(
		pos,
		target,
		up
		);
}

/// <summary>
/// 情報更新
/// </summary>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <param name="list">コマンドリスト参照</param>
void Camera::Map(const DXGIDevice& dxgiDevice, const CommandList& list) noexcept {
	constant.UpdateConst(CameraData{ DirectX::XMMatrixTranspose(view), DirectX::XMMatrixTranspose(proj) });

	auto handle = HeapManager::Ins().GetHeap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV)->GetGPUDescriptorHandleForHeapStart();
	handle.ptr += constant.GetNum() * dxgiDevice.GetDevice()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	list.Get()->SetGraphicsRootConstantBufferView(0, constant.constBuffer->GetGPUVirtualAddress());
}

/// <summary>
/// ヒープ番号取得
/// </summary>
/// <returns>使用しているヒープ番号</returns>
[[nodiscard]] UINT Camera::GetNum() const noexcept {
	return constant.GetNum();
}