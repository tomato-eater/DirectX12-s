#pragma once

#include "RenderTarget.h"

#include "Comm_Fence.h"

/// <summary>
/// スワップチェイン_レンダ―ターゲット管理クラス
/// </summary>
class Swap_Target final {
	SwapChain swapChain{};		//スワップチェイン管理クラスインスタンス

	RenderTarget renderTarget{};//レンダ―ターゲット(バックバッファ)管理クラスインスタンス

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Swap_Target() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Swap_Target() = default;

	/// <summary>
	/// スワップチェインとレンダ―ターゲット(バックバッファ)作成
	/// </summary>
	/// <param name="window">ウィンドウ参照</param>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="command">コマンドグループ参照</param>
	/// <returns>両方作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const Window& window, const DXGIDevice& dxgiDevice, const Comm_Fence& command) noexcept;
	
	/// <summary>
	/// スワップチェインの取得
	/// </summary>
	/// <returns>スワップチェインインスタンス</returns>
	[[nodiscard]] SwapChain GetSwap() const noexcept;
	
	/// <summary>
	/// レンダ―ターゲットの取得
	/// </summary>
	/// <returns>レンダ―ターゲットインスタンス</returns>
	[[nodiscard]] RenderTarget GetTarget() const noexcept;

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