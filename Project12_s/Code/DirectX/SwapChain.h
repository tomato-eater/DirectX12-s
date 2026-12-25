#pragma once

#include "../Window/Window.h"
#include "CommandQueue.h"

/// <summary>
/// スワップチェイン管理クラス
/// </summary>
class SwapChain final {
	Microsoft::WRL::ComPtr<IDXGISwapChain4> swapChain;	//スワップチェイン

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	SwapChain() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~SwapChain() = default;

	/// <summary>
	/// スワップチェイン作成
	/// </summary>
	/// <param name="window">ウィンドウの参照</param>
	/// <param name="bufferCount">バッファー数</param>
	/// <param name="dxgiDevice">DXGIデバイスの参照</param>
	/// <param name="queue">コマンドキューの参照</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const Window& window, const uint8_t bufferCount, const DXGIDevice& dxgiDevice, const CommandQueue& queue) noexcept;

	/// <summary>
	/// スワップチェイン参照
	/// </summary>
	/// <returns>スワップチェインのポインター</returns>
	[[nodiscard]] IDXGISwapChain4* Get() const noexcept;

};