#pragma once

#include "DXGIDevice.h"
#include "../Shader/Shader.h"
#include "../Objects/Layout.h"
#include "RootSignature.h"

/// <summary>
/// パイプラインステート管理クラス
/// </summary>
class PipeLineState {
	Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeLineState{};	//パイプラインステート

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	PipeLineState() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~PipeLineState() = default;

	/// <summary>
	/// パイプラインステート作成
	/// </summary>
	/// <param name="shader">シェーダー参照</param>
	/// <param name="input">インプットレイアウト</param>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="rootSig">ルートシグネチャー参照</param>
	/// <param name="type">ブレンドタイプ</param>
	/// <param name="depth">深度設定</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const Shader& shader, const Element input, const DXGIDevice& dxgiDevice, const RootSignature& rootSig, const int type, const bool depth) noexcept;

	/// <summary>
	/// パイプラインステートの取得
	/// </summary>
	/// <returns>パイプラインステートのポインター</returns>
	[[nodiscard]] ID3D12PipelineState* Get() const noexcept;
};