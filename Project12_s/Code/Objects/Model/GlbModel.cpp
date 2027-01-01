#include "GlbModel.h"

#include <fastgltf/core.hpp>
#include <fastgltf/types.hpp>
#include <filesystem>
#include <algorithm>

#include "../Layout.h"
#include "../../DirectX/Heap.h"

#include <cassert>

#pragma comment(lib, "DirectXTex.lib")

using Microsoft::WRL::ComPtr;

namespace {
	/// <summary>
	/// バッファーからバイト列の先頭ポインタを取得する
	/// </summary>
	/// <param name="gltfBuffer">バッファ</param>
	/// <returns>バイト列のポインター</returns>
	const std::byte* GetBufferDataPtr(const fastgltf::Buffer& gltfBuffer) {
		return std::visit([](const auto& arg) -> const std::byte* {
			using T = std::decay_t<decltype(arg)>;
			if constexpr (std::is_same_v<T, fastgltf::sources::ByteView> || std::is_same_v<T, fastgltf::sources::Array>) {
				return arg.bytes.data();
			}
			else if constexpr (std::is_same_v<T, std::vector<std::byte>>) {
				return arg.data();
			}
			return nullptr;
			}, gltfBuffer.data);
	}
}

/// <summary>
/// モデルバッファー作成
/// </summary>
/// <param name="filePath">ファイルパス</param>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <param name="comm_fence">コマンドセット＿フェンス参照</param>
/// <returns>作成成功 ? true : false </returns>
[[nodiscard]] bool GlbModel::Create(const wchar_t* filePath, const DXGIDevice& dxgiDevice, Comm_Fence& comm_fence) noexcept {
	// ファイル読み込み
	const std::filesystem::path path = filePath;
	auto data = fastgltf::GltfDataBuffer::FromPath(filePath);
	if (data.error() != fastgltf::Error::None) {
		assert(false && "ファイル読み込み_失敗");
		return false;
	}

	// パースの実行
	fastgltf::Parser parser(fastgltf::Extensions::None);
	auto asset = parser.loadGltfBinary(data.get(), path.parent_path(), fastgltf::Options::LoadExternalBuffers | fastgltf::Options::LoadExternalImages);
	if (asset.error() != fastgltf::Error::None) {
		assert(false && "glTFのパース_失敗");
		return false;
	}

	if (asset->buffers.empty()) {
		assert(false && "glTFのバッファーが空");
		return false;
	}

	std::vector<ComPtr<ID3D12Resource>> upBuffer{};
	std::vector<ComPtr<ID3D12Resource>> upTexBuff{};

	comm_fence.Reset(0);

	// 頂点・インデックス用 GPU バッファの作成
	buffer.clear();
	buffer.resize(asset->bufferViews.size());

	for (size_t i = 0; i < asset->bufferViews.size(); ++i) {
		const auto& view = asset->bufferViews[i];
		if (view.byteLength == 0) continue;

		// アクセサから参照されている bufferView のみバッファ化する（画像データなどは除外）
		auto it = std::ranges::find_if(asset->accessors, [i](const fastgltf::Accessor& acc) {
			return acc.bufferViewIndex.has_value() && acc.bufferViewIndex.value() == i;
			});
		if (it == asset->accessors.end()) {
			continue;
		}

		const std::byte* dataPtr = GetBufferDataPtr(asset->buffers[view.bufferIndex]);
		if (!dataPtr) {
			assert(false && "バッファー内のデータが空");
			return false;
		}

		std::span<const std::byte> sourceData(dataPtr + view.byteOffset, view.byteLength);
		if (!CreateBuffer(dxgiDevice, comm_fence, sourceData.data(), sourceData.size_bytes(), buffer[i], upBuffer.emplace_back())) {
			assert(false && "頂点/指数バッファー作成_失敗");
			return false;
		}
	}

	// テクスチャーの読み込み
	textureBuffer.clear();
	std::vector<std::optional<UINT>> textureHeapNums(asset->images.size());

	for (size_t tex = 0; tex < asset->images.size(); ++tex) {
		const uint8_t* compressedDataPtr = nullptr;
		size_t compressedSize = 0;

		if (const auto* pBufferViewIndex = std::get_if<fastgltf::sources::BufferView>(&asset->images[tex].data)) {
			const auto& view = asset->bufferViews[pBufferViewIndex->bufferViewIndex];
			const std::byte* bufferStartPtr = GetBufferDataPtr(asset->buffers[view.bufferIndex]);
			if (bufferStartPtr) {
				compressedDataPtr = reinterpret_cast<const uint8_t*>(bufferStartPtr + view.byteOffset);
				compressedSize = view.byteLength;
			}
		}

		if (compressedDataPtr && compressedSize > 0) {
			DirectX::TexMetadata metadata{};
			DirectX::ScratchImage scratchImage{};
			if (FAILED(DirectX::LoadFromWICMemory(compressedDataPtr, compressedSize, DirectX::WIC_FLAGS_DEFAULT_SRGB, &metadata, scratchImage))) {
				assert(false && "テクスチャー読み込み_失敗");
				return false;
			}
			if (!CreateTexture(dxgiDevice, comm_fence, metadata, *scratchImage.GetImage(0, 0, 0), textureBuffer.emplace_back(), upTexBuff.emplace_back(), textureHeapNums[tex])) {
				assert(false && "テクスチャ―バッファー作成_失敗");
				return false;
			}
		}
	}

	// メッシュごとの描画情報の構築（RenderMesh）
	renMesh.clear();
	for (const auto& mesh : asset->meshes) {
		for (const auto& prim : mesh.primitives) {
			RenderMesh& rMesh = renMesh.emplace_back();

			// マテリアルからテクスチャーのヒープ番号を取得
			if (prim.materialIndex.has_value()) {
				const auto& mat = asset->materials[prim.materialIndex.value()];
				if (mat.pbrData.baseColorTexture.has_value()) {
					size_t texIdx = mat.pbrData.baseColorTexture->textureIndex;
					if (texIdx < asset->textures.size() && asset->textures[texIdx].imageIndex.has_value()) {
						size_t imgIdx = asset->textures[texIdx].imageIndex.value();
						if (imgIdx < textureHeapNums.size()) {
							rMesh.heapNum = textureHeapNums[imgIdx];
						}
					}
				}
			}

			// マテリアル経由で紐付かなかった場合、読み込んだ1枚目のテクスチャーを割り当てる
			if (!rMesh.heapNum.has_value() && !textureHeapNums.empty()) {
				rMesh.heapNum = textureHeapNums[0];
			}

			// インデックスバッファビュー
			if (prim.indicesAccessor.has_value()) {
				const auto& accessor = asset->accessors[prim.indicesAccessor.value()];
				if (accessor.bufferViewIndex.has_value()) {
					size_t viewIdx = accessor.bufferViewIndex.value();
					UINT stride = static_cast<UINT>(fastgltf::getElementByteSize(accessor.type, accessor.componentType));
					const auto& view = asset->bufferViews[viewIdx];

					rMesh.indexCount = static_cast<UINT>(accessor.count);
					rMesh.indexBufferView = {
						.BufferLocation = buffer[viewIdx]->GetGPUVirtualAddress() + accessor.byteOffset,
						.SizeInBytes = static_cast<UINT>(view.byteLength - accessor.byteOffset),
						.Format = accessor.componentType == fastgltf::ComponentType::UnsignedShort ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT
					};
				}
			}

			// 頂点バッファビュー (POSITION スロット0)
			if (auto posIt = prim.findAttribute("POSITION"); posIt != prim.attributes.end()) {
				const auto& accessor = asset->accessors[posIt->accessorIndex];
				if (accessor.bufferViewIndex.has_value()) {
					size_t viewIdx = accessor.bufferViewIndex.value();
					const auto& view = asset->bufferViews[viewIdx];
					UINT stride = static_cast<UINT>(view.byteStride.value_or(fastgltf::getElementByteSize(accessor.type, accessor.componentType)));

					rMesh.vertexBufferView = {
						.BufferLocation = buffer[viewIdx]->GetGPUVirtualAddress() + accessor.byteOffset,
						.SizeInBytes = static_cast<UINT>(view.byteLength - accessor.byteOffset),
						.StrideInBytes = stride
					};
				}
			}

			// 頂点バッファビュー (TEXCOORD_0 スロット1)
			if (auto uvIt = prim.findAttribute("TEXCOORD_0"); uvIt != prim.attributes.end()) {
				const auto& accessor = asset->accessors[uvIt->accessorIndex];
				if (accessor.bufferViewIndex.has_value()) {
					size_t viewIdx = accessor.bufferViewIndex.value();
					const auto& view = asset->bufferViews[viewIdx];
					UINT stride = static_cast<UINT>(view.byteStride.value_or(fastgltf::getElementByteSize(accessor.type, accessor.componentType)));

					rMesh.texCoordView = {
						.BufferLocation = buffer[viewIdx]->GetGPUVirtualAddress() + accessor.byteOffset,
						.SizeInBytes = static_cast<UINT>(view.byteLength - accessor.byteOffset),
						.StrideInBytes = stride
					};
				}
			}

			// 頂点バッファビュー (NORMAL スロット2)
			if (auto normIt = prim.findAttribute("NORMAL"); normIt != prim.attributes.end()) {
				const auto& accessor = asset->accessors[normIt->accessorIndex];
				if (accessor.bufferViewIndex.has_value()) {
					size_t viewIdx = accessor.bufferViewIndex.value();
					const auto& view = asset->bufferViews[viewIdx];
					UINT stride = static_cast<UINT>(view.byteStride.value_or(fastgltf::getElementByteSize(accessor.type, accessor.componentType)));
					

					rMesh.normalView = {
						.BufferLocation = buffer[viewIdx]->GetGPUVirtualAddress() + accessor.byteOffset,
						.SizeInBytes = static_cast<UINT>(view.byteLength - accessor.byteOffset),
						.StrideInBytes = stride
					};
				}
			}			

		}
	}

	// コマンド実行と転送完了待機
	comm_fence.Execute();
	comm_fence.WaitFence();

	return true;
}


/// <summary>
/// オブジェクト描画
/// </summary>
/// <param name="dxgiDevice">DXGIデバイス参照</param>
/// <param name="list">コマンドリスト参照</param>
void GlbModel::Draw(const DXGIDevice& dxgiDevice, const CommandList& list) noexcept {
	auto handle = HeapManager::Ins().GetHeap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV)->GetGPUDescriptorHandleForHeapStart();
	const auto handleSize = dxgiDevice.GetDevice()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	for (const auto& mesh : renMesh) {
		//頂点情報
		if (mesh.vertexBufferView.SizeInBytes > 0) {
			list.Get()->IASetVertexBuffers(0, 1, &mesh.vertexBufferView);
		}
		//テクスチャ情報
		if (mesh.texCoordView.SizeInBytes > 0) {
			list.Get()->IASetVertexBuffers(1, 1, &mesh.texCoordView);
		}
		//法線情報
		if (mesh.normalView.SizeInBytes > 0) {
			list.Get()->IASetVertexBuffers(2, 1, &mesh.normalView);
		}
		//インデックス情報
		if (mesh.indexBufferView.SizeInBytes > 0) {
			list.Get()->IASetIndexBuffer(&mesh.indexBufferView);
		}

		list.Get()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		if (mesh.heapNum.has_value()) {
			auto h = handle;
			h.ptr += static_cast<UINT64>(mesh.heapNum.value()) * handleSize;
			list.Get()->SetGraphicsRootDescriptorTable(2, h);
		}

		list.Get()->DrawIndexedInstanced(mesh.indexCount, 1, 0, 0, 0);
	}
}
