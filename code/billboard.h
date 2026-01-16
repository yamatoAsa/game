//ビルボード描画[billboard.h]

#ifndef BILLBOARD_H
#define BILLBOARD_H

#include <DirectXMath.h>

void Billboard_Initialize();
void Billboard_Finalize();

void Billboard_SetViewMatrix(const DirectX::XMFLOAT4X4& view);

// ピボットオフセット
void Billboard_Draw(int texid, const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT2& scale, const DirectX::XMFLOAT4& color, const DirectX::XMFLOAT2& pivot = { 0.0f, 0.0f });
void Billboard_Draw(int texid, const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT2& scale, const DirectX::XMUINT4& tex_cut, const DirectX::XMFLOAT4& color = {1.0f,1.0f,1.0f,1.0f}, const DirectX::XMFLOAT2& pivot = { 0.0f,0.0f });


#endif //BILLBOARD_H