// skybox_vertex.hlsl
// entry point : VS_Main
// profile     : vs_5_0

cbuffer CameraCB : register(b0)
{
    float4x4 view;
    float4x4 proj;
};

struct VS_IN
{
    float3 pos : POSITION;
};

struct VS_OUT
{
    float4 svpos : SV_POSITION;
    float3 dir : TEXCOORD0;
};

VS_OUT VS_Main(VS_IN vin)
{
    VS_OUT vout;

    // キューブ頂点 = サンプリング方向
    vout.dir = vin.pos;

    // View（平行移動なし）→ Projection
    float4 p = mul(float4(vin.pos, 1.0f), view);

    // ★Skybox最重要ポイント
    // 深度を最奥に固定
    p.z = p.w;

    vout.svpos = mul(p, proj);
    return vout;
}

