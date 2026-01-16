// skybox用シェーダー[skybox_shader.h]

#ifndef SKYBOX_SHADER_H
#define SKYBOX_SHADER_H
#include <DirectXMath.h>
#include <d3d11.h>

bool SkyboxShader_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
void SkyboxRasterizer_Initialize();
void SkyboxShader_Finalize();

void SkyboxShader_Begin(ID3D11DeviceContext* pContext);
void SkyboxShader_SetViewProj(
    ID3D11DeviceContext* pContext,
    const DirectX::XMMATRIX& view,
    const DirectX::XMMATRIX& proj);

#endif // SKYBOX_SHADER_H