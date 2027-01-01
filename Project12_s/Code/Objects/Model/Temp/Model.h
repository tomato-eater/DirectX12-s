#pragma once

#include <d3d12.h>
#include <wrl/client.h>
#include <vector>

#include <DirectXTex.h>

#include "../../../DirectX/Comm_Fence.h"
#include <optional>

/// <summary>
/// 描画パーツ
/// </summary>
struct RenderMesh {
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};	//頂点バッファービュー
	D3D12_VERTEX_BUFFER_VIEW texCoordView{};		//UVバッファービュー
	D3D12_VERTEX_BUFFER_VIEW normalView{};			//法線バッファービュー
	D3D12_INDEX_BUFFER_VIEW indexBufferView{};		//指数バッファービュー
	UINT indexCount{};	//インデックス数
	std::optional<UINT> heapNum{};	//使用しているヒープの番号
};

/// <summary>
/// 描画モデルのテンプレート GPUにデータを渡す設計
/// </summary>
class Model {
protected:
	std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> buffer{};	//頂点_指数バッファー
	std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> textureBuffer{};	//テクスチャーバッファー

	std::vector<RenderMesh> renMesh{};	//描画情報の塊

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Model() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Model() = default;

	/// <summary>
	/// バッファー作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="comm_fence">コマンドセット_フェンス参照</param>
	/// <param name="pData">データポインター</param>
	/// <param name="dataSize">データサイズ</param>
	/// <param name="buffer">頂点/指数_バッファー</param>
	/// <param name="upBuffer">アップロード用バッファ―</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool CreateBuffer(const DXGIDevice& dxgiDevice, const Comm_Fence& comm_fence, const void* pData, const UINT64 dataSize, Microsoft::WRL::ComPtr<ID3D12Resource>& buffer, Microsoft::WRL::ComPtr<ID3D12Resource>& upBuffer) noexcept;

	/// <summary>
	/// テクスチャーバッファー作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="comm_fence">コマンドセット_フェンス参照</param>
	/// <param name="metadata">メタデータ</param>
	/// <param name="image">イメージ</param>
	/// <param name="buffer">テクスチャ―バッファー</param>
	/// <param name="upBuffe">アップロード用バッファ―</param>
	/// <param name="heapNum">ヒープ番号</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool CreateTexture(const DXGIDevice& dxgiDevice, const Comm_Fence& comm_fence, const DirectX::TexMetadata& metadata, const DirectX::Image& image, Microsoft::WRL::ComPtr<ID3D12Resource>& buffer, Microsoft::WRL::ComPtr<ID3D12Resource>& upBuffe, std::optional<UINT>& heapNum) noexcept;

};