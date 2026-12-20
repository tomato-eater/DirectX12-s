cbuffer CameraBuffer : register(b0)
{
    matrix view;
    matrix projection;
}

cbuffer ObjectBuffer : register(b1)
{
    matrix world;
}

Texture2D<float4> tex : register(t0);

SamplerState smp : register(s0);

struct Input
{
    float4 pos : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

struct Output
{
    float4 svPos : SV_POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

Output vs(Input input)
{
    float4 pos = float4(input.pos.xyz, 1.0f);
    float4 worldPos = mul(pos, world);
    float4 viewPos = mul(worldPos, view);
    
    Output output;
    output.svPos = mul(viewPos, projection);
    
    output.normal = normalize(mul(input.normal, (float3x3) world));
    output.uv = input.uv;
    return output;
}

float4 ps(Output input) : SV_TARGET
{
    float4 texColor = tex.Sample(smp, input.uv);
    
    // ピクセル単位で補間された法線を再正規化
    float3 N = normalize(input.normal);
    
    // ライトの向き（例：右上奥から手前へ照らす光）※正規化しておく
    float3 lightDir = normalize(float3(0.5f, 1.0f, -0.5f));
    
    // 光の当たり具合を計算（0.0 ～ 1.0）
    float diffuse = saturate(dot(N, lightDir));
    
    // 影が真っ黒になりすぎないよう環境光（ベース明るさ）を足す（例：0.3〜1.0の範囲にする）
    float brightness = lerp(0.3f, 1.0f, diffuse);
    
    return float4(texColor.rgb * brightness, texColor.a);
}