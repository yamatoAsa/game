// 深度情報頂点シェーダー [shader_vertex_depth.hlsl]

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


// 頂点シェーダーの入力構造体（CPU側の頂点バッファから受け取る）
struct VS_IN
{
    float4 posL : POSITION0; //posLはローカル座標(Local)がくるという意味
};

// 頂点シェーダーの出力構造体（次のステージに渡すデータ）
struct VS_OUT
{
    float4 posH : SV_POSITION; // システム定義の頂点位置（クリップ空間座標）
};


//=============================================================================
// 頂点シェーダ
//=============================================================================
VS_OUT VS_Main(VS_IN vi)
{
    VS_OUT vo;

    vo.posH = mul(vi.posL, mul(mtxworld, mul(mtxview,mtxproj)));
    
    return vo;
}


//    CPU側の頂点バッファ（位置 + 色 + UV）
//    ↓
// → 頂点シェーダー関数（ VS_IN → VS_OUT）
//    ↓
// → ラスタライザ（位置は画面座標に変換、 色とUVは補間される）
//    ↓
// → ピクセルシェーダー
