#include "Swap_Target.h"

#include <cassert>

/// <summary>
/// スワップチェインとレンダ―ターゲット(バックバッファ)作成
/// </summary>
/// <param name="window">ウィンドウ参照</param>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <param name="command">コマンドグループ参照</param>
/// <returns>両方作成成功 ? true : false </returns>
[[nodiscard]] bool Swap_Target::Create(const Window& window, const DXGIDevice& dxgiDevice, const Comm_Fence& command) noexcept {
    //スワップチェイン作成
    if (!swapChain.Create(window, command.GetBuffCount(), dxgiDevice, command.Queue())) {
        assert(false && "スワップチェイン作成_失敗");
        return false;
    }
    //レンダ―ターゲット(バックバッファ)作成
    if (!renderTarget.CreateBack(dxgiDevice, swapChain)) {
        assert(false && "レンダ―ターゲット(バックバッファ)作成_失敗");
        return false;
    }
    return true;
}

/// <summary>
/// スワップチェインの取得
/// </summary>
/// <returns>スワップチェインインスタンス</returns>
[[nodiscard]] SwapChain Swap_Target::GetSwap() const noexcept {
    return swapChain;
}

/// <summary>
/// レンダ―ターゲットの取得
/// </summary>
/// <returns>レンダ―ターゲットインスタンス</returns>
[[nodiscard]] RenderTarget Swap_Target::GetTarget() const noexcept {
    return renderTarget;
}

/// <summary>
/// CPU用ハンドルを取得(RTV)
/// </summary>
/// <param name="index">レンダ―ターゲットインデックス</param>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <returns>CPU用ハンドル(RTV)</returns>
[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE Swap_Target::GetHandleCPU(const UINT index, const DXGIDevice& dxgiDevice) const noexcept {
    return renderTarget.GetHandleCPU(index, dxgiDevice);
}