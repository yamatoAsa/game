// skybox用シェーダー [skybox_shader.cpp]

#include <d3d11.h>
#include <DirectXMath.h>
using namespace DirectX;

#include "direct3d.h"
#include <fstream>

#include "skybox_shader.h"

// シェーダー関連
static ID3D11VertexShader* g_pVertexShader = nullptr;
static ID3D11PixelShader* g_pPixelShader = nullptr;
static ID3D11InputLayout* g_pInputLayout = nullptr;

static ID3D11RasterizerState* g_SkyRS = nullptr;

// 定数バッファ
static ID3D11Buffer* g_pVSConstantBuffer0 = nullptr; // b0 (View + Proj)

// サンプラ
static ID3D11SamplerState* g_pSampler = nullptr;

// 定数バッファ構造
struct CameraCB
{
    XMFLOAT4X4 view;
    XMFLOAT4X4 proj;
};

void SkyboxRasterizer_Initialize()
{
    ID3D11Device* dev = Direct3D_GetDevice();

    D3D11_RASTERIZER_DESC rd{};
    rd.FillMode = D3D11_FILL_SOLID;
    rd.CullMode = D3D11_CULL_FRONT;
    rd.DepthClipEnable = TRUE;

    dev->CreateRasterizerState(&rd, &g_SkyRS);
}

// 初期化
bool SkyboxShader_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    SkyboxRasterizer_Initialize();

    HRESULT hr;

    if (!pDevice || !pContext)
        return false;

    // Vertex Shader 読み込み
    std::ifstream ifs_vs("skybox_vertex.cso", std::ios::binary);
    if (!ifs_vs) return false;

    ifs_vs.seekg(0, std::ios::end);
    std::streamsize vs_size = ifs_vs.tellg();
    ifs_vs.seekg(0, std::ios::beg);

    unsigned char* vsbinary = new unsigned char[vs_size];
    ifs_vs.read((char*)vsbinary, vs_size);
    ifs_vs.close();

    hr = pDevice->CreateVertexShader(vsbinary, vs_size, nullptr, &g_pVertexShader);
    if (FAILED(hr))
    {
        delete[] vsbinary;
        return false;
    }

    // InputLayout
    D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,
          0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };

    hr = pDevice->CreateInputLayout(
        layout,
        ARRAYSIZE(layout),
        vsbinary,
        vs_size,
        &g_pInputLayout
    );

    delete[] vsbinary;

    if (FAILED(hr))
        return false;

    // Pixel Shader 読み込み
    std::ifstream ifs_ps("skybox_pixel.cso", std::ios::binary);
    if (!ifs_ps) return false;

    ifs_ps.seekg(0, std::ios::end);
    std::streamsize ps_size = ifs_ps.tellg();
    ifs_ps.seekg(0, std::ios::beg);

    unsigned char* psbinary = new unsigned char[ps_size];
    ifs_ps.read((char*)psbinary, ps_size);
    ifs_ps.close();

    hr = pDevice->CreatePixelShader(psbinary, ps_size, nullptr, &g_pPixelShader);
    delete[] psbinary;

    if (FAILED(hr))
        return false;

    // 定数バッファ (b0)
    D3D11_BUFFER_DESC bd{};
    bd.ByteWidth = sizeof(CameraCB);
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

    pDevice->CreateBuffer(&bd, nullptr, &g_pVSConstantBuffer0);

    // サンプラ (Cubemap 用)
    D3D11_SAMPLER_DESC sd{};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sd.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;

    pDevice->CreateSamplerState(&sd, &g_pSampler);

    return true;
}

// 解放
void SkyboxShader_Finalize()
{
    SAFE_RELEASE(g_SkyRS);
    SAFE_RELEASE(g_pSampler);
    SAFE_RELEASE(g_pVSConstantBuffer0);
    SAFE_RELEASE(g_pInputLayout);
    SAFE_RELEASE(g_pPixelShader);
    SAFE_RELEASE(g_pVertexShader);
}

// 描画開始
void SkyboxShader_Begin(ID3D11DeviceContext* pContext)
{
    pContext->RSSetState(g_SkyRS);

    pContext->VSSetShader(g_pVertexShader, nullptr, 0);
    pContext->PSSetShader(g_pPixelShader, nullptr, 0);

    pContext->IASetInputLayout(g_pInputLayout);

    pContext->VSSetConstantBuffers(0, 1, &g_pVSConstantBuffer0);
    pContext->PSSetSamplers(0, 1, &g_pSampler);
}

// 行列設定
void SkyboxShader_SetViewProj(
    ID3D11DeviceContext* pContext,
    const XMMATRIX& view,
    const XMMATRIX& proj)
{
    CameraCB cb{};

    // 平行移動を消した View
    XMMATRIX v = view;
    v.r[3] = XMVectorSet(0, 0, 0, 1);

    XMStoreFloat4x4(&cb.view, XMMatrixTranspose(v));
    XMStoreFloat4x4(&cb.proj, XMMatrixTranspose(proj));

    pContext->UpdateSubresource(
        g_pVSConstantBuffer0,
        0,
        nullptr,
        &cb,
        0,
        0
    );
}
