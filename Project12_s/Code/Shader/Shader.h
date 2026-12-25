#pragma once

#include <d3dcompiler.h>
#include <wrl/client.h>

/// <summary>
/// VS_PSシェーダー管理クラス
/// </summary>
class Shader {
	Microsoft::WRL::ComPtr<ID3DBlob> vs{};	//シェーダーオブジェクト
	Microsoft::WRL::ComPtr<ID3DBlob> ps{};	//シェーダーオブジェクト

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Shader() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Shader() = default;

	/// <summary>
	/// シェーダーオブジェクト作成
	/// </summary>
	/// <param name="path">シェーダーパス</param>
	/// <returns>作成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const wchar_t* path) noexcept;

	/// <summary>
	/// シェーダーオブジェクトの取得
	/// </summary>
	/// <returns>シェーダーオブジェクトのポインター</returns>
	[[nodiscard]] ID3DBlob* GetVS() const noexcept;

	/// <summary>
	/// シェーダーオブジェクトの取得
	/// </summary>
	/// <returns>シェーダーオブジェクトのポインター</returns>
	[[nodiscard]] ID3DBlob* GetPS() const noexcept;
};
