#pragma once

#include <vector>
#include "SwapChain.h"

/// <summary>
/// レンダ―ターゲット管理クラス
/// </summary>
class RenderTarget final {
	std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> renderTargets{};	//レンダ―ターゲット
	std::vector<UINT> rtvHeapNum{};	//rtvヒープ番号

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	RenderTarget() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~RenderTarget() = default;

	/// <summary>
	/// バックバッファー用レンダーターゲト作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="swapChain">スワップチェイン参照</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool CreateBack(const DXGIDevice& dxgiDevice, const SwapChain& swapChain) noexcept;

	/// <summary>
	/// レンダーターゲットの取得
	/// </summary>
	/// <param name="index">レンダ―ターゲットインデックス</param>
	/// <returns>レンダ―ターゲットのポインター</returns>
	[[nodiscard]] ID3D12Resource* Get(const UINT index) const noexcept;
	
	/// <summary>
	/// CPU用ハンドルを取得(RTV)
	/// </summary>
	/// <param name="index">レンダ―ターゲットインデックス</param>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <returns>CPU用ハンドル(RTV)</returns>
	[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetHandleCPU(const UINT index, const DXGIDevice& dxgiDevice) const noexcept;

	/// <summary>
	/// GPU用ハンドルの取得(CSU)
	/// </summary>
	/// <param name="index">レンダ―ターゲットインデックス</param>
	/// <returns>GPU用ハンドル(CSU)</returns>
	[[nodiscard]] D3D12_GPU_DESCRIPTOR_HANDLE GetHandleGPU(const UINT index) const noexcept;
};