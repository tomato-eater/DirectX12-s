#pragma once

#include <Windows.h>
#include <array>

/// <summary>
/// 入力管理クラス　シングルトンパターン
/// </summary>
class Input final {
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Input() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Input() = default;

	//コピー禁止
	Input(const Input& r) = delete;
	Input& operator=(const Input& r) = delete;
	//ムーブ禁止
	Input(Input&& r) = delete;
	Input& operator=(Input&& r) = delete;


	std::array<byte, 256> state{};		//キー情報配列
	std::array<byte, 256> prevState{};	//キー情報配列

	std::array<float, 2> mouse{};	//マウス情報

public:

	/// <summary>
	/// インスタンス取得
	/// </summary>
	/// <returns>インスタンス参照</returns>
	static Input& Ins() noexcept {
		static Input instance;
		return instance;
	}

	/// <summary>
	/// 入力情報更新
	/// </summary>
	void Update() noexcept;
	
	/// <summary>
	/// 入力状態更新
	/// </summary>
	/// <param name="pState">キー情報</param>
	void UpdateState(void* pState) noexcept;

	/// <summary>
	/// 入力情報取得
	/// </summary>
	/// <param name="key">取得したい情報</param>
	/// <returns>押されている ? true : false </returns>
	[[nodiscard]] bool PressKey(const uint16_t key) const noexcept;

	/// <summary>
	/// 入力情報取得
	/// </summary>
	/// <param name="key">取得したい情報</param>
	/// <returns>押された ? true : false </returns>
	[[nodiscard]] bool TriggerKey(const uint16_t key) const noexcept;

	/// <summary>
	///　マウス移動量登録
	/// </summary>
	/// <param name="x">マウス移動量 X</param>
	/// <param name="y">マウス移動量 Y</param>
	void UpdateMouse(float x, float y) noexcept;

	/// <summary>
	/// マウス移動量取得
	/// </summary>
	/// <returns>マウス移動量</returns>
	std::array<float, 2> GetMouseMove() noexcept;
};