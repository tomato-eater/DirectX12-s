#include "GameObject.h"

#include "../../Input/Input.h"
#include <string>

/// <summary>
/// カメラ作成
/// </summary>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <returns>作成成功 ? true : false </returns>
[[nodiscard]] bool GameObject::Create(const DXGIDevice& dxgiDevice) noexcept {
	//定数バッファー作成
	if (!constant.CreateConstance(dxgiDevice, sizeof(ObjectData))) {
		assert(false && "定数バッファー作成_失敗");
		return false;
	}
	return true;
}

/// <summary>
/// 座標等の設定
/// </summary>
/// <param name="p">座標</param>
/// <param name="r">回転</param>
/// <param name="s">スケース</param>
void GameObject::Set(DirectX::XMFLOAT3 p, DirectX::XMFLOAT3 r, DirectX::XMFLOAT3 s) noexcept {
	position = p;
	rotation = r;
	scale = s;
}

/// <summary>
/// 更新
/// </summary>
void GameObject::Update() noexcept {
	DirectX::XMFLOAT2 move{};
	if (Input::Ins().PressKey('W')) {
		move.y += 1;
	}
	if (Input::Ins().PressKey('S')) {
		move.y -= 1;
	}
	if (Input::Ins().PressKey('D')) {
		move.x += 1;
	}
	if (Input::Ins().PressKey('A')) {
		move.x -= 1;
	}

	const float length = std::sqrt(move.x * move.x + move.y * move.y);
	if (length > 0.0f) {
		move.x /= length;
		move.y /= length;
	}
	move.x *= 0.05f;
	move.y *= 0.05f;
	
	position.x += move.x;
	position.z += move.y;

	DirectX::XMMATRIX matS = DirectX::XMMatrixScaling(scale.x, scale.y, scale.z);
	DirectX::XMMATRIX matR = DirectX::XMMatrixRotationRollPitchYaw(rotation.x, rotation.y, rotation.z);
	DirectX::XMMATRIX matP = DirectX::XMMatrixTranslation(position.x, position.y, position.z);

	world = matS * matR * matP;

	DirectX::XMMATRIX gltfAxisCorrection = DirectX::XMMatrixRotationX(DirectX::XMConvertToRadians(90.0f));

	world *= gltfAxisCorrection;
}

/// <summary>
/// 情報の更新
/// </summary>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <param name="list">コマンドリスト参照</param>
void GameObject::Map(const DXGIDevice& dxgiDevice, const CommandList& list) noexcept {
	constant.UpdateConst(ObjectData{ DirectX::XMMatrixTranspose(world) });

	auto handle = HeapManager::Ins().GetHeap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV)->GetGPUDescriptorHandleForHeapStart();
	handle.ptr += constant.GetNum() * dxgiDevice.GetDevice()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	list.Get()->SetGraphicsRootDescriptorTable(1, handle);
}

/// <summary>
/// 座標の取得
/// </summary>
/// <returns>座標</returns>
[[nodiscard]] DirectX::XMFLOAT3 GameObject::GetPos() const noexcept {
	return position;
}
