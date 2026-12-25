#pragma once

#include "DXGIDevice.h"

/// <summary>
/// コマンドアロケーター管理クラス
/// </summary>
class CommandAllocator final {
	Microsoft::WRL::ComPtr<ID3D12CommandAllocator> commandAllocator{};	//コマンドアロケーター

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	CommandAllocator() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~CommandAllocator() = default;

	/// <summary>
	/// コマンドアロケーター作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="type">設定したい属性</param>
	/// <returns>作成成功 ? true : false</returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice, const D3D12_COMMAND_LIST_TYPE type) noexcept;

	/// <summary>
	/// コマンドアロケーターの取得
	/// </summary>
	/// <returns>コマンドアロケーターのポインター</returns>
	[[nodiscard]] ID3D12CommandAllocator* Get() const noexcept;
};

