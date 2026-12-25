#include "Input.h"
#include <string>

/// <summary>
/// 入力情報更新
/// </summary>
void Input::Update() noexcept {
	std::memcpy(prevState.data(), state.data(), state.size());
	mouse = {};
}

/// <summary>
/// 入力状態更新
/// </summary>
/// <param name="pState">キー情報</param>
void Input::UpdateState(void* pState) noexcept {
	std::memcpy(state.data(), pState, state.size());
}

/// <summary>
/// 入力情報取得
/// </summary>
/// <param name="key">取得したい情報</param>
/// <returns>押されている ? true : false </returns>
[[nodiscard]] bool Input::PressKey(const uint16_t key) const noexcept {
	return (state[key] & 0x80);
}

/// <summary>
/// 入力情報取得
/// </summary>
/// <param name="key">取得したい情報</param>
/// <returns>押された ? true : false </returns>
[[nodiscard]] bool Input::TriggerKey(const uint16_t key) const noexcept {
	return ((state[key] & 0x80) && !(prevState[key] & 0x80));
}

/// <summary>
///　マウス移動量登録
/// </summary>
/// <param name="x">マウス移動量 X</param>
/// <param name="y">マウス移動量 Y</param>
void Input::UpdateMouse(float x, float y) noexcept {
	mouse = { x,y };
}

/// <summary>
/// マウス移動量取得
/// </summary>
/// <returns>マウス移動量</returns>
std::array<float, 2> Input::GetMouseMove() noexcept {
	return mouse;
}

