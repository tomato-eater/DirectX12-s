#include "Shader.h"

#include <cassert>

#pragma comment(lib, "d3dcompiler.lib")

/// <summary>
/// シェーダーオブジェクト作成
/// </summary>
/// <param name="path">シェーダーパス</param>
/// <returns>作成成功 ? true : false </returns>
[[nodiscard]] bool Shader::Create(const wchar_t* path) noexcept {
    Microsoft::WRL::ComPtr<ID3DBlob> error{};
    //vertex
    if (FAILED(D3DCompileFromFile(path, nullptr, nullptr, "vs", "vs_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &vs, &error))) {
       
        char* p = static_cast<char*>(error->GetBufferPointer());
        assert(false && "シェーダーコンパイル_失敗");
        return false;
    }
    //pixel
    if (FAILED(D3DCompileFromFile(path, nullptr, nullptr, "ps", "ps_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &ps, &error))) {
        char* p = static_cast<char*>(error->GetBufferPointer());
        assert(false && "シェーダーコンパイル_失敗");
        return false;
    }

    return true;
}

/// <summary>
/// シェーダーオブジェクトの取得
/// </summary>
/// <returns>シェーダーオブジェクトのポインター</returns>
[[nodiscard]] ID3DBlob* Shader::GetVS() const noexcept {
    return vs.Get();
}

/// <summary>
/// シェーダーオブジェクトの取得
/// </summary>
/// <returns>シェーダーオブジェクトのポインター</returns>
[[nodiscard]] ID3DBlob* Shader::GetPS() const noexcept {
    return ps.Get();
}