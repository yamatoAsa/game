// テクスチャ管理 [texture.cpp]

#include "texture.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <vector>
#include <assert.h>
#include <string>
#include "direct3d.h"
#include "WICTextureLoader11.h"
using namespace DirectX;



static constexpr int TEXTURE_MAX = 2056; // テクスチャ管理最大数

struct Texture // テクスチャ管理する用の構造体
{
	std::wstring filename;
	unsigned int width; // テクスチャの幅
	unsigned int height; // テクスチャの高さ
	ID3D11Resource* pTexture = nullptr;
	ID3D11ShaderResourceView* pTextureView = nullptr;
};

static Texture g_Textures[TEXTURE_MAX] = {};
static int g_SetTextureIndex = -1; // 管理番号、デフォルトは -1

// 注意！初期化で外部から設定されるもの。Release不要。
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;


ID3D11ShaderResourceView*
Texture_LoadCubemap(const wchar_t* const files[6])
{
	ID3D11Device* device = Direct3D_GetDevice();
	ID3D11DeviceContext* context = Direct3D_GetContext();

	// 6面のテクスチャを一時的に保持
	ID3D11Texture2D* srcTex[6] = {};

	for (int i = 0; i < 6; ++i)
	{
		ID3D11Resource* res = nullptr;
		HRESULT hr = CreateWICTextureFromFile(
			device,
			files[i],
			&res,
			nullptr
		);
		assert(SUCCEEDED(hr));

		res->QueryInterface(__uuidof(ID3D11Texture2D),
			(void**)&srcTex[i]);
		res->Release();
	}

	// テクスチャ情報取得
	D3D11_TEXTURE2D_DESC desc{};
	srcTex[0]->GetDesc(&desc);

	// Cubemap 用に設定
	desc.ArraySize = 6;
	desc.MipLevels = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	desc.CPUAccessFlags = 0;
	desc.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;

	ID3D11Texture2D* cubeTex = nullptr;
	device->CreateTexture2D(&desc, nullptr, &cubeTex);

	// 各面コピー
	for (int i = 0; i < 6; ++i)
	{
		context->CopySubresourceRegion(
			cubeTex,
			D3D11CalcSubresource(0, i, 1),
			0, 0, 0,
			srcTex[i],
			0,
			nullptr
		);
		srcTex[i]->Release();
	}

	// SRV 作成
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};
	srvDesc.Format = desc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
	srvDesc.TextureCube.MipLevels = desc.MipLevels;
	srvDesc.TextureCube.MostDetailedMip = 0;

	ID3D11ShaderResourceView* srv = nullptr;
	device->CreateShaderResourceView(
		cubeTex,
		&srvDesc,
		&srv
	);

	cubeTex->Release();

	return srv;
}


void Texture_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	for (Texture& t : g_Textures)
	{
		t.pTexture = nullptr;
	}

	g_SetTextureIndex = -1;

	// デバイスとデバイスコンテキストの保存
	g_pDevice = pDevice;
	g_pContext = pContext;
}

void Texture_Finalize(void)
{
	Texture_AllRelease();
}

int Texture_Load(const wchar_t* pFilename)
{
	// すでに読み込んでいるものは読み込まない
	for (int i = 0; i < TEXTURE_MAX; i++)
	{
		if (g_Textures[i].filename == pFilename) // 今読み込もうとするファイル名は同じですか
		{
			return i; // 管理番号を返す
		}
	}

	// 空いている管理領域を探す
	for (int i = 0; i < TEXTURE_MAX; i++)
	{
		if (g_Textures[i].pTexture)
		{
			continue; // 使用中
		}


		//テクスチャの読み込み
		HRESULT hr;

			hr = CreateWICTextureFromFile(g_pDevice, g_pContext, pFilename, &g_Textures[i].pTexture, &g_Textures[i].pTextureView);

			ID3D11Texture2D* pTexture = (ID3D11Texture2D*)g_Textures[i].pTexture;
			D3D11_TEXTURE2D_DESC t2desc;
			pTexture->GetDesc(&t2desc);
			g_Textures[i].width = t2desc.Width;
			g_Textures[i].height = t2desc.Height;

		if (FAILED(hr))
		{
			MessageBoxW(nullptr, L"テクスチャの読み込みに失敗しました", pFilename, MB_OK | MB_ICONERROR);
			return -1;
		}

		g_Textures[i].filename = pFilename;

		return i; // 管理番号を返す
	}
}

void Texture_AllRelease()
{
	for (Texture& t : g_Textures)
	{
		t.filename.clear(); // ファイル名削除
		SAFE_RELEASE(t.pTexture);
		SAFE_RELEASE(t.pTextureView);
	}
}

/*
void Texture_SetTexture(int texid)
{
	// テクスチャ設定
	if (texid < 0)
	{
		return; // 管理番号は-1の場合
	}

	g_SetTextureIndex = texid;

	g_pContext->PSSetShaderResources(0, 1, &g_Textures[texid].pTextureView);
}
*/

void Texture_SetTexture(int texid, int slot)
{
	// テクスチャ設定
	if (texid < 0) return;
	{
		//g_SetTextureIndex = texid;

		g_pContext->PSSetShaderResources(slot, 1, &g_Textures[texid].pTextureView);
	}

	//g_SetTextureIndex = texid;

	//g_pContext->PSSetShaderResources(0, 1, &g_Textures[texid].pTextureView);
}

unsigned int Texture_Width(int texid)
{
	if (texid < 0)
	{
		return 0;
	}
	return g_Textures[texid].width;
}

unsigned int Texture_Height(int texid)
{
	if (texid < 0)
	{
		return 0;
	}
	return g_Textures[texid].height;
}
