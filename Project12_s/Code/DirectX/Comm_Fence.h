#pragma once

#include <array>

#include "CommandList.h"
#include "Fence.h"
#include "SwapChain.h"

/// <summary>
/// コマンド_キュー_アロケーター_リスト フェンス管理クラス
/// </summary>
class Comm_Fence final {
	static constexpr uint8_t bufferCount = 2;				//バッファー数
	CommandQueue queue{};									//コマンドキュー管理インスタンス
	std::array<CommandAllocator, bufferCount> allocators{};	//コマンドアロケーター管理インスタンス(複数)
	CommandList list{};										//コマンドリスト管理インスタンス

	Fence fence{};								//フェンス管理インスタンス
	std::array<uint64_t, bufferCount> values{};	//フェンス値
	uint64_t next = 1;							//次のフェンス値

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Comm_Fence() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Comm_Fence() = default;

	/// <summary>
	/// コマンド_キュー_アロケーター_リスト フェンス作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイスの参照</param>
	/// <param name="type">リストの属性</param>
	/// <returns>全て作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice, const D3D12_COMMAND_LIST_TYPE type) noexcept;

	/// <summary>
	/// バッファー数取得
	/// </summary>
	/// <returns>バッファー数</returns>
	[[nodiscard]] uint8_t GetBuffCount() const noexcept;

	/// <summary>
	/// コマンドキューの取得
	/// </summary>
	/// <returns>コマンドキューのインスタンス</returns>
	[[nodiscard]] CommandQueue Queue() const noexcept;

	/// <summary>
	/// コマンドアロケーターの取得
	/// </summary>
	/// <param name="index">アロケーターインデックス</param>
	/// <returns>コマンドアロケーターのインスタンス</returns>
	[[nodiscard]] CommandAllocator Allocator(uint8_t index) const noexcept;

	/// <summary>
	/// コマンドコマンドリストの取得
	/// </summary>
	/// <returns>コマンドコマンドリストのインスタンス</returns>
	[[nodiscard]] CommandList List() const noexcept;

	/// <summary>
	/// フェンス待機
	/// </summary>
	void WaitFence() noexcept;

	/// <summary>
	/// フェンスの確認　コマンドアロケーターとコマンドリストのリセット
	/// </summary>
	/// <param name="index">コマンドアロケーターインデックス</param>
	void Reset(uint8_t index) noexcept;

	/// <summary>
	/// ビューポート_シザー矩形の設定
	/// </summary>
	/// <param name="size">縦横サイズ</param>
	void ViewportRect(const std::pair<uint16_t, uint16_t> size) noexcept;

	/// <summary>
	/// コマンドリスト閉鎖　リストをキューに送信
	/// </summary>
	void Execute() noexcept;

	/// <summary>
	/// プレゼント　フェンス更新
	/// </summary>
	/// <param name="swapChain">スワップチェイン参照</param>
	/// <param name="backBuffIdx">バックバッファーインデックス</param>
	void Present(const SwapChain& swapChain, const uint8_t backBuffIdx) noexcept;
};