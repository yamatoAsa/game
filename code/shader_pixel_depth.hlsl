// ライトなしピクセルシェーダー [shader_pixel_depth.hlsl]

struct PS_IN
{
    float4 posH : SV_POSITION;
};

float4 PS_Main(PS_IN pi) : SV_TARGET
{
    return float4(pi.posH.z, pi.posH.z, pi.posH.z, 1.0f);

}