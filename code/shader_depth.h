// シェーダー [shader_depth.h]

#ifndef SHADER_DEPTH_H
#define	SHADER_DEPTH_H

#include <d3d11.h>
#include <DirectXMath.h>

bool ShaderDepth_Initialize();
void ShaderDepth_Finalize();

void ShaderDepth_SetWorldMatrix(const DirectX::XMMATRIX& matrix);

void ShaderDepth_Begin();

#endif // SHADER_DEPTH_H
