#include "Comm_Fence.h"

#include <cassert>

/// <summary>
/// コマンド_キュー_アロケーター_リスト フェンス作成
/// </summary>
/// <param name="dxgiDevice">DXGIデバイスの参照</param>
/// <param name="type">リストの属性</param>
/// <returns>全て作成成功 ? true : false </returns>
[[nodiscard]] bool Comm_Fence::Create(const DXGIDevice& dxgiDevice, const D3D12_COMMAND_LIST_TYPE type) noexcept {
	//コマンドキュー作成
	if (!queue.Create(dxgiDevice)) {
		assert(false && "コマンドキュー作成_失敗");
		return false;
	}
	//コマンドアロケーター作成(複数)
	for (auto& allocator : allocators) {
		if (!allocator.Create(dxgiDevice, type)) {
			assert(false && "コマンドアロケーター作成_失敗");
			return false;
		}
	}
	//コマンドリスト作成
	if (!list.Create(dxgiDevice, allocators.at(0), type)) {
		assert(false && "コマンドリスト作成_失敗");
		return false;
	}
	//フェンス作成
	if (!fence.Create(dxgiDevice)) {
		assert(false && "フェンス作成_失敗");
		return false;
	}
	return true;
}

/// <summary>
/// バッファー数取得
/// </summary>
/// <returns>バッファー数</returns>
[[nodiscard]] uint8_t Comm_Fence::GetBuffCount() const noexcept {
	return bufferCount;
}

/// <summary>
/// コマンドキューの取得
/// </summary>
/// <returns>コマンドキューのインスタンス</returns>
[[nodiscard]] CommandQueue Comm_Fence::Queue() const noexcept {
	return queue;
}

/// <summary>
/// コマンドアロケーターの取得
/// </summary>
/// <param name="index">アロケーターインデックス</param>
/// <returns>コマンドアロケーターのインスタンス</returns>
[[nodiscard]] CommandAllocator Comm_Fence::Allocator(const uint8_t index) const noexcept {
	if (index < 0 || allocators.size() <= index) {
		assert(false && "コマンドアロケーター_範囲外を指定");
		return CommandAllocator{};
	}
	return allocators.at(index);
}

/// <summary>
/// コマンドコマンドリストの取得
/// </summary>
/// <returns>コマンドコマンドリストのインスタンス</returns>
[[nodiscard]] CommandList Comm_Fence::List() const noexcept {
	return list;
}

/// <summary>
/// フェンス待機
/// </summary>
void Comm_Fence::WaitFence() noexcept {
	queue.Get()->Signal(fence.GetFence(), next);
	fence.Check(next);
	values = { next, next };
	next++;
}

/// <summary>
/// フェンスの確認　コマンドアロケーターとコマンドリストのリセット
/// </summary>
/// <param name="index">コマンドアロケーターインデックス</param>
void Comm_Fence::Reset(const uint8_t index) noexcept {
	if (index < 0 || values.size() <= index) {
		assert(false && "フェンス値_範囲外");
		return;
	}
	//フェンスの確認
	fence.Check(values.at(index));

	if (index < 0 || allocators.size() <= index) {
		assert(false && "コマンドアロケータリセット_失敗");
		return;
	}
	//リセット
	allocators.at(index).Get()->Reset();
	list.Get()->Reset(allocators.at(index).Get(), nullptr);
}

/// <summary>
/// ビューポート_シザー矩形の設定
/// </summary>
/// <param name="size">縦横サイズ</param>
void Comm_Fence::ViewportRect(const std::pair<uint16_t, uint16_t> size) noexcept {
	//ビューボードの設定
	D3D12_VIEWPORT viewport{
		0.0f, 0.0f,
		static_cast<float>(size.first), static_cast<float>(size.second),
		0.0f, 1.0f
	};
	list.Get()->RSSetViewports(1, &viewport);

	//シザー矩形の設定
	D3D12_RECT rect = {
		0, 0,
		static_cast<INT64>(size.first), static_cast<UINT64>(size.second)
	};
	list.Get()->RSSetScissorRects(1, &rect);
}

/// <summary>
/// コマンドリスト閉鎖　リストをキューに送信
/// </summary>
void Comm_Fence::Execute() noexcept {
	//コマンドリスト閉鎖
	list.Get()->Close();
	//リスト→キューに送信
	ID3D12CommandList* ppLists[] = { list.Get() };
	queue.Get()->ExecuteCommandLists(_countof(ppLists), ppLists);
}

/// <summary>
/// プレゼント　フェンス更新
/// </summary>
/// <param name="swapChain">スワップチェイン参照</param>
/// <param name="backBuffIdx">バックバッファーインデックス</param>
void Comm_Fence::Present(const SwapChain& swapChain, const uint8_t backBuffIdx) noexcept {
	//プレゼント
	swapChain.Get()->Present(1, 0);
	//フェンス更新
	queue.Get()->Signal(fence.GetFence(), next);
	values.at(backBuffIdx) = next++;
}