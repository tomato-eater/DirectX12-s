#pragma once

#include <Windows.h>
#include <utility>

/// <summary>
/// ウィンドウ管理クラス
/// </summary>
class Window final {
	HWND handle{};		//ウィンドウハンドル
	std::pair<uint16_t, uint16_t> size{};	//ウィンドウサイズ

	/// <summary>
	/// メッセージプロ―ジャー
	/// </summary>
	/// <param name="hwnd">ハンドル</param>
	/// <param name="uMsg">発生したメッセージ</param>
	/// <param name="wParam">追加情報_1</param>
	/// <param name="lParam">追加情報_2</param>
	/// <returns>結果</returns>
	[[nodiscard]] static LRESULT CALLBACK MyWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Window() = default;
	/// <summary>
	/// デストラクタ
	/// </summary>
	~Window() = default;


	/// <summary>
	/// ウィンドウ生成
	/// </summary>
	/// <param name="hInstance">インスタンスハンドル</param>
	/// <param name="title">タイトル</param>
	/// <param name="s">(ウィンドウサイズ)</param>
	/// <returns>生成成功 ? true : false </returns>
	[[nodiscard]] bool Create(const HINSTANCE hInstance, const wchar_t* title, const std::pair<uint16_t, uint16_t> s = {}) noexcept;

	/// <summary>
	/// ウィンドウハンドル取得
	/// </summary>
	/// <returns>ウィンドウハンドル</returns>
	[[nodiscard]] HWND GetHandle() const noexcept;

	/// <summary>
	/// ウィンドウサイズ取得
	/// </summary>
	/// <returns>ウィンドウサイズ</returns>
	[[nodiscard]] std::pair<uint16_t, uint16_t> GetSize() const noexcept;


	/// <summary>
	/// メッセージループ
	/// </summary>
	/// <returns>ループするか ? true : false</returns>
	[[nodiscard]] bool messageLoop() const noexcept;
};

