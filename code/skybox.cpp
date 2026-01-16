// ‹ó‚Ì•\Ž¦[skybox.cpp]

#include "skybox.h"
#include "skybox_shader.h"
#include "direct3d.h"
#include <DirectXMath.h>

using namespace DirectX;


struct SkyVertex
{
    XMFLOAT3 pos;
};

static ID3D11ShaderResourceView* g_pSkyCubemapSRV = nullptr;

static ID3D11Buffer* g_VB = nullptr;
static ID3D11Buffer* g_IB = nullptr;


void SkyBox_Initialize()
{
    SkyVertex vertices[] =
    {
        {{-1,  1, -1}}, {{ 1,  1, -1}}, {{ 1, -1, -1}}, {{-1, -1, -1}},
        {{-1,  1,  1}}, {{ 1,  1,  1}}, {{ 1, -1,  1}}, {{-1, -1,  1}},
    };

    uint16_t indices[] =
    {
        0,1,2, 0,2,3,
        4,6,5, 4,7,6,
        4,5,1, 4,1,0,
        3,2,6, 3,6,7,
        4,0,3, 4,3,7,
        1,5,6, 1,6,2
    };

    ID3D11Device* dev = Direct3D_GetDevice();

    D3D11_BUFFER_DESC bd{};
    bd.Usage = D3D11_USAGE_DEFAULT;
    bd.ByteWidth = sizeof(vertices);
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA sd{};
    sd.pSysMem = vertices;
    dev->CreateBuffer(&bd, &sd, &g_VB);

    bd.ByteWidth = sizeof(indices);
    bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
    sd.pSysMem = indices;
    dev->CreateBuffer(&bd, &sd, &g_IB);
}

void SkyBox_Finalize()
{
    SAFE_RELEASE(g_VB);
    SAFE_RELEASE(g_IB);
}

void DrawSkyBox()
{
    ID3D11DeviceContext* ctx = Direct3D_GetContext();

    UINT stride = sizeof(SkyVertex);
    UINT offset = 0;
    ctx->IASetVertexBuffers(0, 1, &g_VB, &stride, &offset);
    ctx->IASetIndexBuffer(g_IB, DXGI_FORMAT_R16_UINT, 0);
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    ctx->DrawIndexed(36, 0, 0);
}

void SkyBox_SetCubemap(ID3D11ShaderResourceView* cubemapSRV)
{
    g_pSkyCubemapSRV = cubemapSRV;
}

void SkyBox_Draw(
    const XMFLOAT4X4& view,
    const XMFLOAT4X4& proj
)
{
    if (!g_pSkyCubemapSRV)
        return;

    ID3D11DeviceContext* ctx = Direct3D_GetContext();

    // Skyboxê—p[“x
    Direct3D_SetDepthSkybox();

    SkyboxShader_Begin(ctx);

    SkyboxShader_SetViewProj(
        ctx,
        XMLoadFloat4x4(&view),
        XMLoadFloat4x4(&proj)
    );

    ctx->PSSetShaderResources(0, 1, &g_pSkyCubemapSRV);

    DrawSkyBox();

    Direct3D_SetDepthEnable(true);
    Direct3D_SetRasterizerDefault();
}



