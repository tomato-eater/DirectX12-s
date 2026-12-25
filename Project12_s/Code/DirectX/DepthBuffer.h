#pragma once

#include <wrl/client.h>
#include <d3d12.h>

#include "../Window/Window.h"
#include "DXGIDevice.h"

/// <summary>
/// 深度バッファー管理クラス
/// </summary>
class DepthBuffer final {
	Microsoft::WRL::ComPtr<ID3D12Resource> buffer{};	//デプスバッファ―
	UINT heapNum{};		//ヒープ番号
	D3D12_CPU_DESCRIPTOR_HANDLE handle{};	//ハンドル

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	DepthBuffer() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~DepthBuffer() = default;

	/// <summary>
	/// 深度バッファー作成
	/// </summary>
	/// <param name="window">ウィンドウ参照</param>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const Window& window, const DXGIDevice& dxgiDevice) noexcept;

	/// <summary>
	/// 深度ハンドルの取得
	/// </summary>
	/// <returns>深度ハンドル</returns>
	[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetHandle() const noexcept;
};