#pragma once

#include "CommandAllocator.h"

/// <summary>
/// コマンドリスト管理クラス
/// </summary>
class CommandList final {
	Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList{};	//コマンドリスト

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	CommandList() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~CommandList() = default;

	/// <summary>
	/// コマンドリスト作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="allocator">コマンドアロケーター参照</param>
	/// <param name="type">設定したい属性</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice, const CommandAllocator& allocator, const D3D12_COMMAND_LIST_TYPE type) noexcept;

	/// <summary>
	/// コマンドリストの取得
	/// </summary>
	/// <returns>コマンドリストのポインター</returns>
	[[nodiscard]] ID3D12GraphicsCommandList* Get() const noexcept;

	/// <summary>
	/// リソースバリア変更
	/// </summary>
	/// <param name="resource">レンダーターゲットのポインター</param>
	/// <param name="before">変更前の設定</param>
	/// <param name="after">変更後の設定</param>
	void ResourceBarrier(const Microsoft::WRL::ComPtr<ID3D12Resource> resource, const D3D12_RESOURCE_STATES before, const D3D12_RESOURCE_STATES after) noexcept;
};