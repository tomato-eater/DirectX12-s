#pragma once

#include "Temp/Model.h"
#include "../../DirectX/Comm_Fence.h"
#include "../Const/ConstantBuffer.h"

/// <summary>
/// 二次元オブジェクト管理クラス
/// </summary>
class Polygon2D final : public Model{
public:
	Polygon2D() = default;
	~Polygon2D() = default;

	/// <summary>
	/// 頂点_指数_バッファー作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="comm_fence">コマンドセット_フェンス参照</param>
	/// <param name="path">テクスチャ―パス</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice, Comm_Fence& comm_fence, const wchar_t* path) noexcept;

	/// <summary>
	/// オブジェクト描画
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="list">コマンドリスト参照</param>
	void Draw(const DXGIDevice& dxgiDevice, const CommandList& list) noexcept;
};