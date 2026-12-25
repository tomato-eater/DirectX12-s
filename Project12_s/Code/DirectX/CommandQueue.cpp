#include "CommandQueue.h"

#include <cassert>

/// <summary>
/// コマンドキューの作成
/// </summary>
/// <param name="dxgiDevice">DXGIデバイスの参照</param>
/// <returns>作成成功 ? true : false </returns>
[[nodiscard]] bool CommandQueue::Create(const DXGIDevice& dxgiDevice) noexcept {
	//キューの設定
	D3D12_COMMAND_QUEUE_DESC desc{};
	desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
	desc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
	desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
	desc.NodeMask = 0;
	//キュー作成
	if (FAILED(dxgiDevice.GetDevice()->CreateCommandQueue(&desc, IID_PPV_ARGS(&commandQueue)))) {
		assert(false && "コマンドキュー作成_失敗");
		return false;
	}
	return true;
}

/// <summary>
/// コマンドキューの取得
/// </summary>
/// <returns>コマンドキューのポインター</returns>
[[nodiscard]] ID3D12CommandQueue* CommandQueue::Get() const noexcept {
	if (!commandQueue) {
		assert(false && "コマンドキュー配布_失敗");
		return nullptr;
	}
	return commandQueue.Get();
}