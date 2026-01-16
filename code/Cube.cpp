// 3Dキューブの表示 [Cube.cpp]

#include "Cube.h"
#include "direct3d.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "shader3D.h"
#include "texture.h"
#include "shader_depth.h"

static constexpr int NUM_VERTEX = 4 * 6; // 頂点数
static constexpr int NUM_INDEX = 3 * 2 * 6; // 頂点数

static int g_CubeTexId = -1;
static ID3D11Buffer* g_pVertexBuffer = nullptr; // 頂点バッファ
static ID3D11Buffer* g_pIndexBuffer = nullptr; // インデックスバッファ

static ID3D11ShaderResourceView* g_pTexture = nullptr; // テクスチャ

// 注意！初期化で外部から設定されるもの。Release不要。
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;

// 3D頂点構造体
struct Vertex3D
{
	XMFLOAT3 position; // 頂点座標
	XMFLOAT3 normal;   // 法線
	XMFLOAT4 color;    // 色
	XMFLOAT2 texcoord; // UV
};

static Vertex3D g_CubeVertex[24]
{
	// 前面 (Z+)
	  {{-0.5, 0.5,-0.5}, { 0.0, 0.0,-1.0},{1.0,1.0,1.0,1.0} ,{ 0.0f, 0.0f }}, //0
	  {{ 0.5,-0.5,-0.5}, { 0.0, 0.0,-1.0},{1.0,1.0,1.0,1.0} ,{ 1.0f, 1.0f }}, //1
	  {{-0.5,-0.5,-0.5}, { 0.0, 0.0,-1.0},{1.0,1.0,1.0,1.0} ,{ 0.0f, 1.0f }}, //2
	//{{-0.5, 0.5,-0.5}, { 0.0, 0.0,-1.0},{1.0,1.0,1.0,1.0} ,{ 0.0f, 0.0f }},
	  {{ 0.5, 0.5,-0.5}, { 0.0, 0.0,-1.0},{1.0,1.0,1.0,1.0} ,{ 1.0f, 0.0f }}, //3
	//{{ 0.5,-0.5,-0.5}, { 0.0, 0.0,-1.0},{1.0,1.0,1.0,1.0} ,{ 1.0f, 1.0f }}, 

	// 背面 (Z-)
	  { {-0.5,-0.5, 0.5}, {1.0,0.0,0.0},{1.0,1.0,1.0,1.0},{ 0.0f, 0.0f }}, //4 
	  {  {0.5, 0.5, 0.5}, {1.0,0.0,0.0},{1.0,1.0,1.0,1.0}, { 1.0f, 1.0f }}, //5
	  { {-0.5, 0.5, 0.5}, {1.0,0.0,0.0},{1.0,1.0,1.0,1.0} , { 0.0f, 1.0f }}, //6
	//{ {-0.5,-0.5, 0.5}, {1.0,0.0,0.0},{1.0,1.0,1.0,1.0} , { 0.0f, 0.0f }},
	  {  {0.5,-0.5, 0.5}, {1.0,0.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 0.0f }}, //7
	//{  {0.5, 0.5, 0.5}, {1.0,0.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 1.0f }},

	// 左面 (X-)
	  { {-0.5,-0.5,-0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0}, { 0.0f, 0.0f }},
	  { {-0.5, 0.5, 0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 1.0f }},
	  { {-0.5, 0.5,-0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 0.0f, 1.0f }},
	//{ {-0.5,-0.5,-0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 0.0f, 0.0f }},
	  { {-0.5,-0.5, 0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 0.0f }},
	//{ {-0.5, 0.5,-0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 1.0f }},

	// 右面 (X+)
	  {   { 0.5,0.5,-0.5}, {0.0,1.0,0.0},{1.0,1.0,1.0,1.0 }, { 0.0f, 0.0f }},
	  {  { 0.5, -0.5,0.5}, {0.0,1.0,0.0},{1.0,1.1,0.0,1.0} , { 1.0f, 1.0f }},
	  {{ 0.5, -0.5, -0.5}, {0.0,1.0,0.0},{1.0,1.0,0.0,1.0} , { 0.0f, 1.0f }},
	//{   { 0.5,0.5,-0.5}, {0.0,1.0,0.0},{1.0,1.0,0.0,1.0} , { 0.0f, 0.0f }},
	  {   { 0.5,0.5, 0.5}, {0.0,1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 0.0f }},
	//{ { 0.5, -0.5, 0.5}, {0.0,1.0,0.0},{1.0,1.0,0.0,1.0} , { 1.0f, 1.0f }},

	// 上面 (Y+)
	  {   {-0.5, 0.5,0.5}, {0.0,1.0,0.0},{1.0,1.0,1.0,1.0}, {0.0f, 0.0f}}, //16
	  {  {0.5, 0.5, -0.5}, {0.0,1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 1.0f }}, //17
	  {{ -0.5, 0.5, -0.5}, {0.0,1.0,0.0},{1.0,1.0,1.0,1.0} , { 0.0f, 1.0f }}, //18
	//{   {-0.5, 0.5,0.5}, {0.0,1.0,0.0},{1.0,0.0,0.0,1.0} , { 0.0f, 0.0f }},
	  {  { 0.5, 0.5, 0.5}, {0.0,1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 0.0f }}, //19
	//{  { 0.5, 0.5,-0.5}, {0.0,1.0,0.0},{1.0,0.0,0.0,1.0} , { 1.0f, 1.0f }},
	
	
	// 下面 (Y-)
	  { {-0.5,-0.5,-0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0}, { 0.0f, 0.0f }},
	  { { 0.5,-0.5, 0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 1.0f }},
	  { {-0.5,-0.5, 0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 0.0f, 1.0f }},
	//{ {-0.5,-0.5,-0.5}, {0.0,-1.0,0.0},{0.0,1.0,1.0,1.0} , { 0.0f, 0.0f }},
	  { { 0.5,-0.5,-0.5}, {0.0,-1.0,0.0},{1.0,1.0,1.0,1.0} , { 1.0f, 0.0f }},
	//{ { 0.5,-0.5, 0.5}, {0.0,-1.0,0.0},{0.0,1.0,1.0,1.0} , { 1.0f, 1.0f }},
};

static unsigned short g_CubeIndex[]{
	0,1,2,0,3,1,
	4,5,6,4,7,5,
	8,9,10,8,11,9,
	12,13,14,12,15,13,
	16,17,18,16,19,17,
	20,21,22,20,23,21
};
void Cube_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	// デバイスとデバイスコンテキストの保存
	g_pDevice = pDevice;
	g_pContext = pContext;

	
	// 頂点バッファ生成
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(Vertex3D) * NUM_VERTEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA sd{};
	sd.pSysMem = g_CubeVertex;

	g_pDevice->CreateBuffer(&bd, &sd, &g_pVertexBuffer);


	// インデックスバッファ作成
	bd.ByteWidth = sizeof(unsigned short) * NUM_INDEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	sd.pSysMem = g_CubeIndex;

	g_pDevice->CreateBuffer(&bd, &sd, &g_pIndexBuffer);

	g_CubeTexId = Texture_Load(L"resources/wood.png");
}

void Cube_Finalize(void)
{
	SAFE_RELEASE(g_pIndexBuffer);
	SAFE_RELEASE(g_pVertexBuffer);
}

void Cube_Draw(const DirectX::XMMATRIX& mtxWorld)
{
	//ピクセルシェーダーに色を設定
	Shader3D_SetColor({ 1.0,1.0,1.0,1.0 });
	//シェーダーを描画パイプラインに設定
	Shader3D_Begin();
	Texture_SetTexture(g_CubeTexId);
	// 頂点バッファを描画パイプラインに設定
	UINT stride = sizeof(Vertex3D);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	//インデックスバッファを描画パイプラインに設定
	g_pContext->IASetIndexBuffer(g_pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);

	// プリミティブトポロジ設定
	g_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//頂点シェーダーにワールド座標変換行列を作成
	Shader3D_SetWorldMatrix(mtxWorld);

	g_pContext->DrawIndexed(NUM_INDEX,0,0); //面を増やしたら頂点の数も変わるから6の部分を変えていく 6,12,18...
}

void Cube_DepthDraw(int tex_id,const DirectX::XMMATRIX& mtxWorld)
{
	//シェーダーを描画パイプラインに設定
	ShaderDepth_Begin();

	// 頂点バッファを描画パイプラインに設定
	UINT stride = sizeof(Vertex3D);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	//インデックスバッファを描画パイプラインに設定
	g_pContext->IASetIndexBuffer(g_pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);

	// プリミティブトポロジ設定
	g_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//頂点シェーダーにワールド座標変換行列を作成
	ShaderDepth_SetWorldMatrix(mtxWorld);

	g_pContext->DrawIndexed(NUM_INDEX, 0, 0); //面を増やしたら頂点の数も変わるから6の部分を変えていく 6,12,18...
}


void Cube_Draw(int texid, const DirectX::XMMATRIX& mtxWorld)
{
	//ピクセルシェーダーに色を設定
	Shader3D_SetColor({ 1.0,1.0,1.0,1.0 });
	//シェーダーを描画パイプラインに設定
	Shader3D_Begin();
	Texture_SetTexture(texid);
	// 頂点バッファを描画パイプラインに設定
	UINT stride = sizeof(Vertex3D);
	UINT offset = 0;
	g_pContext->IASetVertexBuffers(0, 1, &g_pVertexBuffer, &stride, &offset);

	//インデックスバッファを描画パイプラインに設定
	g_pContext->IASetIndexBuffer(g_pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);

	// プリミティブトポロジ設定
	g_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//頂点シェーダーにワールド座標変換行列を作成
	Shader3D_SetWorldMatrix(mtxWorld);

	g_pContext->DrawIndexed(NUM_INDEX, 0, 0); //面を増やしたら頂点の数も変わるから6の部分を変えていく 6,12,18...
}

AABB Cube_GetAABB(const DirectX::XMFLOAT3& position)
{
	return
	{
		{position.x - 0.5f,position.y - 0.5f,position.z - 0.5f},
		{position.x + 0.5f,position.y + 0.5f,position.z + 0.5f}
	};
}
