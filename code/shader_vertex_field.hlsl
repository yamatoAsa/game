// 3D描画用頂点シェーダー [shader_vertex_field.hlsl]


// 定数バッファ

// 投影変換行列
cbuffer VS_CONSTANT_BUFFER : register(b0)
{
    float4x4 mtxworld;
};

// ワールド座標変換行列
cbuffer VS_CONSTANT_BUFFER : register(b1)
{
    float4x4 mtxview;
};

cbuffer VS_CONSTANT_BUFFER : register(b2)
{
    float4x4 mtxproj;
};

cbuffer VS_CONSTANT_BUFFER : register(b3)
{
    float4x4 light_view_proj;
};

/*
cbuffer VS_CONSTANT_BUFFER : register(b3)
{
    float4 ambient_color;
};

cbuffer VS_CONSTANT_BUFFER : register(b4)
{
    float4 directional_world_vector;
    float4 directional_color;
};
*/

// 頂点シェーダーの入力構造体（CPU側の頂点バッファから受け取る）
struct VS_IN
{
    float4 posL    : POSITION0; //posLはローカル座標(Local)がくるという意味
    float4 normalL : NORMAL0;
    float4 blend   : COLOR0;
    float2 uv      : TEXCOORD0;
};

// 頂点シェーダーの出力構造体（次のステージに渡すデータ）
struct VS_OUT
{
    float4 posH        : SV_POSITION; // システム定義の頂点位置（クリップ空間座標）
    float4 posW        : POSITION0;
    float4 posLightWVP : POSITION1;
    float4 normalW     : NORMAL0;
    float4 blend       : COLOR0;
    float2 uv          : TEXCOORD0;
};


//=============================================================================
// 頂点シェーダ
//=============================================================================
VS_OUT VS_Main(VS_IN vi)
{
    VS_OUT vo;
    
    // 座標変換
    /*float4 mtxWV = mul(vi.posL, mtxworld);
    float4 posWV = mul(posW, mtxview);
    vo.posH = mul(posWV, mtxproj);*/ // ローカル座標と変換座標の掛け算
    
    float4x4 mtxWV = mul(mtxworld, mtxview);
    float4x4 mtxWVP = mul(mtxWV, mtxproj);
    vo.posH = mul(vi.posL, mtxWVP);
    
        // ライトビュープロジェクション空間へ座標変換
    vo.posLightWVP = mul(vi.posL, mul(mtxworld, light_view_proj));
    
        //普通のワールド変換行列×
    //ワールド変換行列の転置逆行列
    float4 normalW = mul(float4(vi.normalL.xyz, 0.0f), mtxworld);
    vo.normalW = normalize(normalW);
    vo.posW = mul(vi.posL, mtxworld);
    
    vo.blend = vi.blend; //地面のテクスチャのブレンド値はそのままパススルー
    
    vo.uv = vi.uv;
    
    return vo;
}