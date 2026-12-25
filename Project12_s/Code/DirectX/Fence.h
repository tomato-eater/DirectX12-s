#pragma once

#include "DXGIDevice.h"
#include <cstdint>

/// <summary>
/// フェンス管理クラス
/// </summary>
class Fence final {
	Microsoft::WRL::ComPtr<ID3D12Fence> fence{};	//フェンス
	HANDLE event{};		//フェンスのイベント

public:
	Fence() = default;
	~Fence() = default;

	/// <summary>
	/// フェンス_イベント作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <returns>全て作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice) noexcept;

	/// <summary>
	/// フェンスの確認
	/// </summary>
	/// <param name="value">フェンスの値</param>
	void Check(const uint64_t value) const noexcept;

	/// <summary>
	/// フェンスの取得
	/// </summary>
	/// <returns>フェンスのポインター</returns>
	[[nodiscard]] ID3D12Fence* GetFence() const noexcept;
};