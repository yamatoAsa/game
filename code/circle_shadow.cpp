// 丸影の表示 [circle_shdow.cpp]

#include "circle_shadow.h"
#include "direct3d.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "shader3D_unlit.h"
#include "texture.h"
#include "Collision.h"
#include "map.h"

static constexpr int NUM_VERTEX = 4; // 頂点数

static ID3D11Buffer* g_pVertexBuffer = nullptr; // 頂点バッファ

static int g_TexId = -1;

// シャドウ構造体
struct Shadow
{
	XMFLOAT3 position; // 座標
	XMFLOAT3 normal; // 法線
	XMFLOAT4 color;    // 色
	XMFLOAT2 texcoord; // UV
};

void CircleShadow_Initialize()
{
	Shadow vertex[]
	{
	{{-0.5f, 0.0f ,  0.5f }, { 0.0f, 1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f, 1.0f}, { 0.0f, 0.0f }}, //0
	{{ 0.5f, 0.0f , 0.5f }, { 0.0f, 1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f, 1.0f}, { 1.0f, 0.0f }}, //1
	{{-0.5f, 0.0f ,- 0.5f }, { 0.0f,-1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f, 1.0f}, { 0.0f, 1.0f }}, //2
	{{ 0.5f, 0.0f ,-0.5f }, { 0.0f,-1.0f, 0.0f },{ 1.0f, 1.0f, 1.0f, 1.0f}, { 1.0f, 1.0f }}, //3
	};

	// 頂点バッファ生成
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(Shadow) * NUM_VERTEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA sd{};
	sd.pSysMem = vertex;

	Direct3D_GetDevice()->CreateBuffer(&bd, &sd, &g_pVertexBuffer);

	//影のテクスチャ入れる
	g_TexId = Texture_Load(L"resources/shadow.png");
}

void CircleShadow_Finalize()
{
	Shader3DUnlit_Finalize();
	SAFE_RELEASE(g_pVertexBuffer);
}

void CircleShadow_Draw(const DirectX::XMFLOAT3& position)
{
	float y = -1000.0f;

	// 地面との当たり判定(position.yより下)
	AABB shadow_aabb = { {position.x - 0.5f, position.y - 10.0f,position.z - 0.5f},{position.x + 0.5f, position.y,position.z + 0.5f} };

	//　重力にひかれた関係で物体に当たったか？
	for (int i = 0; i < Map_GetObjectCount(); i++)
	{
		//ここがオブジェクトによって変わるはず
		AABB object = Map_GetObject(i)->Collision;
		bool isHit = Collision_IsOverlapAABB(object, shadow_aabb);

		if (isHit)
		{
			if (y < object.max.y) //上にたぶん乗っかった
			{
				y = object.max.y;
			}
		}
	}
	Shader3DUnlit_Begin();

	//ピクセルシェーダーに色を設定
	Shader3DUnlit_SetColor({1.0f, 1.0f, 1.0f, 1.0f});

	Texture_SetTexture(g_TexId);

	// 頂点バッファを描画パイプラインに設定
	UINT stride = sizeof(Shadow);
	UINT offset = 0;
	Direct3D_GetContext()->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	// プリミティブトポロジ設定
	Direct3D_GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	// テクスチャの大きさと描画位置
	Shader3DUnlit_SetWorldMatrix(XMMatrixScaling(2.5f,1.0f,2.5f) * XMMatrixTranslation(position.x,y + 0.001,position.z));

	Direct3D_GetContext()->Draw(NUM_VERTEX, 0); //面を増やしたら頂点の数も変わるから6の部分を変えていく 6,12,18...
}
