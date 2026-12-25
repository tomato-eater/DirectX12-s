#include "CommandAllocator.h"

#include <cassert>

/// <summary>
/// コマンドアロケーター作成
/// </summary>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <param name="type">設定したい属性</param>
/// <returns>作成成功 ? true : false</returns>
[[nodiscard]] bool CommandAllocator::Create(const DXGIDevice& dxgiDevice, const D3D12_COMMAND_LIST_TYPE type) noexcept {
	//コマンドアロケーター作成
	if (FAILED(dxgiDevice.GetDevice()->CreateCommandAllocator(type, IID_PPV_ARGS(&commandAllocator)))) {
		assert(false && "コマンドアロケーター作成_失敗");
		return false;
	}
	return true;
}

/// <summary>
/// コマンドアロケーターの取得
/// </summary>
/// <returns>コマンドアロケーターのポインター</returns>
[[nodiscard]] ID3D12CommandAllocator* CommandAllocator::Get() const noexcept {
	if (!commandAllocator) {
		assert(false && "コマンドアロケーター配布_失敗");
		return nullptr;
	}
	return commandAllocator.Get();
}