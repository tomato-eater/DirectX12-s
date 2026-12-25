#pragma once

#include "../Const/ConstantBuffer.h"

#include "../../DirectX/CommandList.h"

/// <summary>
/// オブジェクト管理クラス　今回はPlayerとして使用
/// </summary>
class GameObject {
	ConstantBuffer<ObjectData> constant{};	//定数バッファー管理インスタンス

	DirectX::XMMATRIX world{};	//行列

	DirectX::XMFLOAT3 position{};	//位置
	DirectX::XMFLOAT3 rotation{};	//回転
	DirectX::XMFLOAT3 scale{};		//尺度

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	GameObject() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~GameObject() = default;

	/// <summary>
	/// カメラ作成
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const DXGIDevice& dxgiDevice) noexcept;

	/// <summary>
	/// 座標等の設定
	/// </summary>
	/// <param name="p">座標</param>
	/// <param name="r">回転</param>
	/// <param name="s">スケース</param>
	void Set(DirectX::XMFLOAT3 p, DirectX::XMFLOAT3 r, DirectX::XMFLOAT3 s) noexcept;

	/// <summary>
	/// 更新
	/// </summary>
	void Update() noexcept;

	/// <summary>
	/// 情報の更新
	/// </summary>
	/// <param name="dxgiDevice">DXGIデバイス参照</param>
	/// <param name="list">コマンドリスト参照</param>
	void Map(const DXGIDevice& dxgiDevice, const CommandList& list) noexcept;

	/// <summary>
	/// 座標の取得
	/// </summary>
	/// <returns>座標</returns>
	[[nodiscard]] DirectX::XMFLOAT3 GetPos() const noexcept;

	/// <summary>
	/// ヒープ番号取得
	/// </summary>
	/// <returns>使用しているヒープ番号</returns>
	[[nodiscard]] UINT GetNum() const noexcept;
};