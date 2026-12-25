#pragma once

#include "../Window/Window.h"

#include "../DirectX/DXGIDevice.h"
#include "../DirectX/Swap_Target.h"

#include "../DirectX/RootSignature.h"
#include "../DirectX/PipeLineState.h"
#include "../DirectX/DepthBuffer.h"

#include "../Shader/Shader.h"

#include "../Objects/Camera/Camera.h"
#include "../Objects/Model/Polygon2D.h"
#include "../Objects/Model/GameObject.h"

#include "../Objects/Model/GlbModel.h"

/// <summary>
/// メイン管理クラス
/// </summary>
class Main final {
	Window window{};				//ウィンドウ管理インスタンス
	DXGIDevice dxgiDevice{};		//DXGI_ファクトリー_アダプターとD3D12デバイス管理インスタンス
	Comm_Fence comm_fence{};		//コマンド_キュー_アロケーター リスト_イベント管理インスタンス
	Swap_Target swap_target{};		////スワップチェイン_レンダ―ターゲット(バックバッファ)管理インスタンス

	Shader shader{};				//VS_PS用シェーダー管理インスタンス
	RootSignature rootSig{};		//ルートシグネチャー管理インスタンス
	PipeLineState pipeLine{};		//パイプラインステート管理インスタンス
	DepthBuffer depthBuffer{};		//深度バッファー管理インスタンス

	Camera camera{};				//カメラ管理インスタンス
	GameObject object{};			//オブジェクト管理インスタンス

	Polygon2D poly{};				//2Dポリゴン管理インスタンス

	GlbModel glbModel{};			//glbモデル管理インスタンス

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Main() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Main() = default;

	/// <summary>
	/// 初期化
	/// </summary>
	/// <param name="hInstance">インスタンス</param>
	/// <returns>初期化成功 ? true : false</returns>
	[[nodiscard]] bool Initialize(const HINSTANCE hInstance);

	/// <summary>
	/// ループ処理
	/// </summary>
	void Loop() noexcept;
};