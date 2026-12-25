#pragma once

#include "Temp/Model.h"
#include "../../DirectX/Comm_Fence.h"
#include "../Const/ConstantBuffer.h"

/// <summary>
/// glbモデル管理クラス
/// </summary>
class GlbModel final : public Model{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	GlbModel() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~GlbModel() = default;

	/// <summary>
	/// モデルバッファー作成
	/// </summary>
	/// <param name="filePath">ファイルパス</param>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="comm_fence">コマンドセット＿フェンス参照</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const wchar_t* filePath, const DXGIDevice& dxgiDevice, Comm_Fence& comm_fence) noexcept;

	/// <summary>
	/// オブジェクト描画
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="list">コマンドリスト参照</param>
	void Draw(const DXGIDevice& dxgiDevice, const CommandList& list) noexcept;

};