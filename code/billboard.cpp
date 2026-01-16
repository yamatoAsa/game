//ビルボード描画[billboard.cpp]

#include "billboard.h"
#include "direct3d.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "shaderbillboard.h"
#include "texture.h"
#include "playercamera.h"

static constexpr int NUM_VERTEX = 4; // 頂点数

static ID3D11Buffer* g_pVertexBuffer = nullptr; // 頂点バッファ

static XMFLOAT4X4 g_mtxView{}; // ビュー行列の並行成分をカットした行列

// ビルボード頂点構造体
struct VertexBillboard
{
	XMFLOAT3 position; // 頂点座標
	XMFLOAT4 color;    // 色
	XMFLOAT2 texcoord; // UV
};


void Billboard_Initialize()
{
	ShaderBillboard_Initialize();

	VertexBillboard vertex[]
	{
	{{-0.5f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f}, { 0.0f, 0.0f }}, //0
	{{ 0.5f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f}, { 1.0f, 0.0f }}, //1
	{{-0.5f,-0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f}, { 0.0f, 1.0f }}, //2
	{{ 0.5f,-0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f}, { 1.0f, 1.0f }}, //3
	};

	// 頂点バッファ生成
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(VertexBillboard) * NUM_VERTEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA sd{};
	sd.pSysMem = vertex;

	Direct3D_GetDevice()->CreateBuffer(&bd, &sd, &g_pVertexBuffer);
}

void Billboard_Finalize()
{
	ShaderBillboard_Finalize();
	SAFE_RELEASE(g_pVertexBuffer);
}

void Billboard_SetViewMatrix(const DirectX::XMFLOAT4X4& view)
{
	// カメラ行列の平行移動成分をカット
	g_mtxView = view;
	g_mtxView._41 = g_mtxView._42 = g_mtxView._43 = 0.0f;
}

void Billboard_Draw(int texid, const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT2& scale, const DirectX::XMUINT4& tex_cut, const DirectX::XMFLOAT4& color, const DirectX::XMFLOAT2& pivot)
{
	float uv_x = (float)tex_cut.x / Texture_Width(texid);
	float uv_y = (float)tex_cut.y / Texture_Height(texid);
	float uv_w = (float)tex_cut.z / Texture_Width(texid);
	float uv_h = (float)tex_cut.w / Texture_Height(texid);

	ShaderBillboard_SetUVParameter({ { uv_w, uv_h }, { uv_x, uv_y } });

	ShaderBillboard_Begin();
	//ピクセルシェーダーに色を設定
	ShaderBillboard_SetColor(color);

	Texture_SetTexture(texid);

	// 頂点バッファを描画パイプラインに設定
	UINT stride = sizeof(VertexBillboard);
	UINT offset = 0;
	Direct3D_GetContext()->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	// プリミティブトポロジ設定
	Direct3D_GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//頂点シェーダーにワールド座標変換行列を作成

	//カメラ行列の回転だけ逆行列を作る
	//XMMATRIX iv = XMMatrixInverse(nullptr, XMLoadFloat4x4(&mtxCamera));
	//　正方直行行列の逆行列は転置行列に等しい
	XMMATRIX iv = XMMatrixTranspose(XMLoadFloat4x4(&g_mtxView));

	//　回転軸までのオフセット行列
	XMMATRIX pivot_offset = XMMatrixTranslation(-pivot.x, -pivot.y, 0.0f);

	XMMATRIX s = XMMatrixScaling(scale.x, scale.y, 1.0f);
	XMMATRIX t = XMMatrixTranslation(position.x + pivot.x, position.y + pivot.y, position.z);
	ShaderBillboard_SetWorldMatrix(s * pivot_offset * iv * t);

	Direct3D_GetContext()->Draw(NUM_VERTEX, 0); //面を増やしたら頂点の数も変わるから6の部分を変えていく 6,12,18...
}

/*
void Billboard_Draw(int texid, const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT2& scale, const DirectX::XMUINT4& tex_cut,const DirectX::XMFLOAT4& color, const DirectX::XMFLOAT2& pivot)
{
	ShaderBillboard_SetUVParameter({ {1.0f,1.0f}, {0.0f,0.0f} });

	ShaderBillboard_Begin();
	//ピクセルシェーダーに色を設定
	ShaderBillboard_SetColor(color);

	Texture_SetTexture(texid);

	// 頂点バッファを描画パイプラインに設定
	UINT stride = sizeof(VertexBillboard);
	UINT offset = 0;
	Direct3D_GetContext()->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	// プリミティブトポロジ設定
	Direct3D_GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//頂点シェーダーにワールド座標変換行列を作成

	//カメラ行列の回転だけ逆行列を作る
	//XMMATRIX iv = XMMatrixInverse(nullptr, XMLoadFloat4x4(&mtxCamera));
	//　正方直行行列の逆行列は転置行列に等しい
	XMMATRIX iv = XMMatrixTranspose(XMLoadFloat4x4(&g_mtxView));

	//　回転軸までのオフセット行列
	XMMATRIX pivot_offset = XMMatrixTranslation(-pivot.x, -pivot.y, 0.0f);

	XMMATRIX s = XMMatrixScaling(scale.x, scale.y, 1.0f);
	XMMATRIX t = XMMatrixTranslation(position.x + pivot.x, position.y + pivot.y, position.z);
	ShaderBillboard_SetWorldMatrix(s * pivot_offset * iv * t);

	Direct3D_GetContext()->Draw(NUM_VERTEX, 0); //面を増やしたら頂点の数も変わるから6の部分を変えていく 6,12,18...
}
*/

void Billboard_Draw(int texid, const DirectX::XMFLOAT3& position,const DirectX::XMFLOAT2& scale, const DirectX::XMFLOAT4& color, const DirectX::XMFLOAT2& pivot)
{
	ShaderBillboard_SetUVParameter({ {1.0f,1.0f}, {0.0f,0.0f} });

	ShaderBillboard_Begin();
		//ピクセルシェーダーに色を設定
	ShaderBillboard_SetColor(color);

	Texture_SetTexture(texid);

	// 頂点バッファを描画パイプラインに設定
	UINT stride = sizeof(VertexBillboard);
	UINT offset = 0;
	Direct3D_GetContext()->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	// プリミティブトポロジ設定
	Direct3D_GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//頂点シェーダーにワールド座標変換行列を作成

	//カメラ行列の回転だけ逆行列を作る
	//XMMATRIX iv = XMMatrixInverse(nullptr, XMLoadFloat4x4(&mtxCamera));
	//　正方直行行列の逆行列は転置行列に等しい
	XMMATRIX iv = XMMatrixTranspose(XMLoadFloat4x4(&g_mtxView));

	//　回転軸までのオフセット行列
	XMMATRIX pivot_offset = XMMatrixTranslation(-pivot.x, -pivot.y, 0.0f);

	XMMATRIX s = XMMatrixScaling(scale.x, scale.y, 1.0f);
	XMMATRIX t = XMMatrixTranslation(position.x + pivot.x, position.y + pivot.y, position.z);
	ShaderBillboard_SetWorldMatrix(s * pivot_offset * iv * t);

	Direct3D_GetContext()->Draw(NUM_VERTEX, 0); //面を増やしたら頂点の数も変わるから6の部分を変えていく 6,12,18...
}
