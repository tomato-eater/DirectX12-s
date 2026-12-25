#include "Fence.h"

#include <cassert>

/// <summary>
/// フェンス_イベント作成
/// </summary>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <returns>全て作成成功 ? true : false </returns>
[[nodiscard]] bool Fence::Create(const DXGIDevice& dxgiDevice) noexcept {
	//フェンス作成
	if (FAILED(dxgiDevice.GetDevice()->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)))) {
		assert(false && "フェンス作成_失敗");
		return false;
	}
	//イベント作成
	event = CreateEvent(nullptr, false, false, L"WAIT_GPU");
	if (!event) {
		assert(false && "イベント作成_失敗");
		return false;
	}
	return true;
}

/// <summary>
/// フェンスの確認
/// </summary>
/// <param name="value">フェンスの値</param>
void Fence::Check(const uint64_t value) const noexcept {
	if (!fence) {
		assert(false && "フェンス_未作成");
		return;
	}
	//フェンス値が設定された値以上か
	if (fence->GetCompletedValue() < value) {
		fence->SetEventOnCompletion(value, event);
		WaitForSingleObject(event, INFINITE);
	}
}

/// <summary>
/// フェンスの取得
/// </summary>
/// <returns>フェンスのポインター</returns>
[[nodiscard]] ID3D12Fence* Fence::GetFence() const noexcept {
	if (!fence) {
		assert(false && "フェンス配布_失敗");
		return nullptr;
	}
	return fence.Get();
}