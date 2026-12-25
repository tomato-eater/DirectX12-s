#pragma once

#include "../Const/ConstantBuffer.h"
#include "../../Window/Window.h"

#include "../../DirectX/DXGIDevice.h"
#include "../../DirectX/CommandList.h"

/// <summary>
/// カメラ管理クラス
/// </summary>
class Camera final {
	ConstantBuffer<CameraData> constant{};	//定数バッファー管理インスタンス

	DirectX::XMMATRIX view{};	//ビュー行列
	DirectX::XMMATRIX proj{};	//射影行列

	float yaw{};	//左右
	float pitch{};	//上下
	float radius{};	//距離

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Camera() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Camera() = default;

	/// <summary>
	/// カメラ作成
	/// </summary>
	/// <param name="dxgiDevice">>DXGIデバイス参照</param>
	/// <returns>作成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice) noexcept;
	
	/// <summary>
	/// 座標等の設定
	/// </summary>
	/// <param name="r">ターゲットとの距離</param>
	/// <param name="window">ウィンドウの参照</param>
	void Set(const float r, const Window& window) noexcept;

	/// <summary>
	/// 更新
	/// </summary>
	/// <param name="targetPos">注目点</param>
	void Update(const DirectX::XMFLOAT3 targetPos) noexcept;

	/// <summary>
	/// 情報更新
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="list">コマンドリスト参照</param>
	void Map(const DXGIDevice& dxgiDevice, const CommandList& list) noexcept;

	/// <summary>
	/// ヒープ番号取得
	/// </summary>
	/// <returns>使用しているヒープ番号</returns>
	[[nodiscard]] UINT GetNum() const noexcept;
};