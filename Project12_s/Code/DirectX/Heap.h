#pragma once

#include <vector>
#include <unordered_map>
#include <memory>
#include <optional>

#include "DXGIDevice.h"

/// <summary>
/// ヒープ管理クラス　シングルトンパターン
/// </summary>
class HeapManager final {
	/// <summary>
	/// コンストラクタ
	/// </summary>
	HeapManager() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~HeapManager() = default;

	//コピー禁止
	HeapManager(const HeapManager&) = default;
	HeapManager& operator=(const HeapManager&) = default;
	//ムーブ禁止
	HeapManager(HeapManager&&) = default;
	HeapManager& operator=(HeapManager&&) = default;

	/// <summary>
	/// ヒープ制御クラス
	/// </summary>
	class Heap final {
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> heap{};	//ヒープ
		std::vector<bool> free{};	//空きヒープ

	public:
		Heap() = default;
		~Heap() = default;

		/// <summary>
		/// ヒープの作成
		/// </summary>
		/// <param name="device">デバイスのポインター</param>
		/// <param name="type">ヒープ属性</param>
		/// <param name="num">作成するヒープ数</param>
		/// <param name="shaderVisible">シェーダーからの参照を可能にするか</param>
		/// <returns>作成成功 ? true : false </returns>
		[[nodiscard]] bool Set(ID3D12Device* device, const D3D12_DESCRIPTOR_HEAP_TYPE type, const UINT num, const bool shaderVisible) noexcept;

		/// <summary>
		/// ヒープの取得
		/// </summary>
		/// <returns>ヒープのポインター </returns>
		[[nodiscard]] ID3D12DescriptorHeap* GetHeap() const noexcept;

		/// <summary>
		/// 空きがあるヒープ番号を取得
		/// </summary>
		/// <returns>ヒープの番号</returns>
		[[nodiscard]] std::optional<UINT> GetNum() noexcept;

		/// <summary>
		/// ヒープの解放
		/// </summary>
		/// <param name="num">解放したいヒープの番号</param>
		void Release(UINT num) noexcept;
	};

	std::unordered_map<UINT, std::unique_ptr<Heap>> map{};	//ヒープマップ

	/// <summary>
	/// ヒープ作成
	/// </summary>
	/// <param name="device">デバイスのポインター</param>
	/// <param name="type">ヒープ属性</param>
	/// <param name="num">作成するヒープ数</param>
	/// <param name="shaderVisible">シェーダーからの参照を可能にするか</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Set(ID3D12Device* device, const D3D12_DESCRIPTOR_HEAP_TYPE type, const UINT num, const bool shaderVisible) noexcept;

public:

	/// <summary>
	/// インスタンス取得
	/// </summary>
	/// <returns>インスタンス参照 </returns>
	static HeapManager& Ins() noexcept {
		static HeapManager instance;
		return instance;
	}

	/// <summary>
	/// ヒープ作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice) noexcept;

	/// <summary>
	/// ヒープの取得
	/// </summary>
	/// <param name="type">取得したいヒープの属性</param>
	/// <returns>ヒープのポインター</returns>
	[[nodiscard]] ID3D12DescriptorHeap* GetHeap(const D3D12_DESCRIPTOR_HEAP_TYPE type) const noexcept;

	/// <summary>
	/// ヒープの空いている番号取得
	/// </summary>
	/// <param name="type">取得したいヒープの属性</param>
	/// <returns>ヒープの番号</returns>
	[[nodiscard]] std::optional<UINT> GetNum(const D3D12_DESCRIPTOR_HEAP_TYPE type) const noexcept;

	/// <summary>
	/// ヒープを解放
	/// </summary>
	/// <param name="type">ヒープの属性</param>
	/// <param name="num">解放したい番号</param>
	void Release(const D3D12_DESCRIPTOR_HEAP_TYPE type, UINT num) const noexcept;
};