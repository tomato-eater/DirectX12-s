#pragma once

#include "DXGIDevice.h"

/// <summary>
/// コマンドキュー管理クラス
/// </summary>
class CommandQueue final{
	Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue{};	//コマンドキュー

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	CommandQueue() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~CommandQueue() = default;

	/// <summary>
	/// コマンドキューの作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイスの参照</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice) noexcept;

	/// <summary>
	/// コマンドキューの取得
	/// </summary>
	/// <returns>コマンドキューのポインター</returns>
	[[nodiscard]] ID3D12CommandQueue* Get() const noexcept;
};