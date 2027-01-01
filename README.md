# DirectX12 3D描画パイプライン実装

## 概要
ゲームエンジンの裏側を理解するため、C++およびDirectX 12を用いてゼロから3Dモデル描画を実装した学習リポジトリです。

## 構成

| パス | 内容 |
| --- | --- |
| `Project12_s/Assets` | 自作のモデルなど |
| `Project12_s/Code/DirectX` | DirectX での描画で必要なもの |
| `Project12_s/Code/Input` | 入力システム |
| `Project12_s/Code/Main` | エントリー |
| `Project12_s/Code/Object` | 定数バッファやモデルの読み込み、カメラ |
| `Project12_s/Code/Shader` | シェーダーコンパイル・HLSL |
| `Project12_s/Code/Window` | ウィンドウの表示 |

## 工夫
- GPUメモリへの事前データ転送による描画
  - 頂点・インデックスデータ等をあらかじめGPU側へ転送・配置することで、毎フレームのCPU-GPU間転送コストを削減し、描画するようにしました。
  - [] Project12_s/Code/Object/Model 内の Temp/Model と GlbModel 

- マウスの相対移動量による視点移動
  - 加速設定の影響を受けることなく、カメラが動くようにしました。
  - [] Project12_s/Code 内の Window/Window や Input/Input 、 Objects/Camera/Camera


## 開発・ビルド環境
- OS: Windows 11 / IDE: Visual Studio 2022
- 言語 / API: C++ / DirectX 12 / HLSL
- 依存パッケージ管理: vcpkg（`vcpkg.json` により必要なライブラリを管理）
