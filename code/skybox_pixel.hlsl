// skybox_pixel.hlsl
// entry point : PS_Main
// profile     : ps_5_0

TextureCube g_SkyTex : register(t0);
SamplerState g_SkySampler : register(s0);

struct PS_IN
{
    float4 svpos : SV_POSITION;
    float3 dir : TEXCOORD0;
};

float4 PS_Main(PS_IN pin) : SV_TARGET
{
    // 方向ベクトルは必ず正規化
    float3 d = normalize(pin.dir);

    // Cubemap サンプリング
    return g_SkyTex.Sample(g_SkySampler, d);
}

