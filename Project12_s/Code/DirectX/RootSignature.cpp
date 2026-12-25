#include "RootSignature.h"

#include <cassert>

/// <summary>
/// ルートシグネチャー作成
/// </summary>
/// <param name="rDesc">ルートシグネチャーの設定</param>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <returns>作成成功 ? true : false </returns>
[[nodiscard]] bool RootSignature::Create(const D3D12_ROOT_SIGNATURE_DESC& rDesc, const DXGIDevice& dxgiDevice) noexcept {
	//ルートシグネチャーのシリアライズ
	Microsoft::WRL::ComPtr<ID3D10Blob> rootBlob{};
	Microsoft::WRL::ComPtr<ID3D10Blob> error{};
	if (FAILED(D3D12SerializeRootSignature(&rDesc, D3D_ROOT_SIGNATURE_VERSION_1_0, &rootBlob, &error))) {
		if (error) {
			const char* msg = static_cast<const char*>(error->GetBufferPointer());
			OutputDebugStringA(msg);
			OutputDebugStringA("\n");
		}
		assert(false && "ルートシグネチャーのシリアライズ_失敗");
		return false;
	}
	//ルートシグネチャーの作成
	if (FAILED(dxgiDevice.GetDevice()->CreateRootSignature(0, rootBlob->GetBufferPointer(), rootBlob->GetBufferSize(), IID_PPV_ARGS(&rootSignature)))) {
		assert(false && "ルートシグネチャー作成_失敗");
		return false;
	}
	return true;
}

/// <summary>
/// ルートシグネチャーの取得
/// </summary>
/// <returns>ルートシグネチャーのポインター</returns>
[[nodiscard]] ID3D12RootSignature* RootSignature::Get() const noexcept {
	if (!rootSignature) {
		assert(false && "ルートシグネチャー配布_失敗");
		return nullptr;
	}
	return rootSignature.Get();
}