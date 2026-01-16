// ‹ó‚Ì•\Ž¦[skybox.h]


#ifndef SKYBOX_H
#define SKYBOX_H

#include <d3d11.h>
#include <DirectXMath.h>

void SkyBox_Initialize();
void SkyBox_Finalize();

void DrawSkyBox();

void SkyBox_SetCubemap(ID3D11ShaderResourceView* cubemapSRV);


void SkyBox_Draw(
    const DirectX::XMFLOAT4X4& view,
    const DirectX::XMFLOAT4X4& proj
);

#endif //SKYBOX_H