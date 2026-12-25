#pragma once

#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl/client.h>

/// <summary>
/// DirectX Graphics Infrastructure (DXGI) デバイス管理クラス
/// </summary>
class DXGIDevice final {
	Microsoft::WRL::ComPtr<IDXGIFactory6> factory{};	//DXGIファクトリー
	Microsoft::WRL::ComPtr<IDXGIAdapter4> adapter{};	//DXGIアダプター
	Microsoft::WRL::ComPtr<ID3D12Device> device{};		//D3D12デバイス

	/// <summary>
	/// DXGIファクトリーの作成
	/// </summary>
	/// <returns>生成成功 ? true : false </returns>
	[[nodiscard]] bool CreateFactory() noexcept;

	/// <summary>
	/// DXGIアダプターの作成
	/// </summary>
	/// <returns>生成成功 ? true : false </returns>
	[[nodiscard]] bool CreateAdapter() noexcept;

	/// <summary>
	/// D3D12デバイスの作成
	/// </summary>
	/// <returns>生成成功 ? true : false </returns>
	[[nodiscard]] bool CreateDevice() noexcept;

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	DXGIDevice() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~DXGIDevice() = default;

	/// <summary>
	/// ファクトリー、アダプター、デバイスの作成
	/// </summary>
	/// <returns>生成成功 ? true : false </returns>
	[[nodiscard]] bool Create() noexcept;

	/// <summary>
	/// DXGIファクトリー取得
	/// </summary>
	/// <returns>DXGIファクトリーのポインター </returns>
	[[nodiscard]] IDXGIFactory6* GetFactory() const noexcept;

	/// <summary>
	/// DXGIアダプターの取得
	///	</summary>
	/// <returns>DXGIアダプターのポインター </returns>
	[[nodiscard]] IDXGIAdapter4* GetAdapter() const noexcept;

	/// <summary>
	/// D3D12デバイスの取得
	/// </summary>
	/// <returns>D3D12デバイスのポインター </returns>
	[[nodiscard]] ID3D12Device* GetDevice() const noexcept;
};