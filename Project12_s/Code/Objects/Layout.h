#pragma once

#include <d3d12.h>
#include <DirectXMath.h>
#include <utility>

using Element = std::pair<D3D12_INPUT_ELEMENT_DESC*, size_t>;


namespace Structure {
	//ポリー
	struct Poly {
		struct Vertex {
			DirectX::XMFLOAT3 pos;
		};
		//レイアウト
		static Element Layout() {
			static D3D12_INPUT_ELEMENT_DESC layout[] = {
				{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
			};
			return { layout, _countof(layout) };
		}
	};

	//スクリーン頂点構造体
	struct Model2D {
		//頂点_UV
		struct Vertex {
			DirectX::XMFLOAT3 pos;
			DirectX::XMFLOAT2 uv;
		};
		//レイアウト
		static Element Layout() {
			static D3D12_INPUT_ELEMENT_DESC layout[] = {
				{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
				{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,	 1, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}
			};
			return { layout, _countof(layout) };
		}
	};

	//3Dモデル構造体
	struct Model3D_glb {
		struct Vertex {
			DirectX::XMFLOAT3 pos;
			DirectX::XMFLOAT3 normal;
			DirectX::XMFLOAT2 tex;
		};
		//レイアウト
		static Element Layout() {
			static D3D12_INPUT_ELEMENT_DESC layout[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT   , 1, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
			{ "NORMAL"  , 0, DXGI_FORMAT_R32G32B32_FLOAT, 2, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
			};
			return { layout, _countof(layout) };
		}
	};
}