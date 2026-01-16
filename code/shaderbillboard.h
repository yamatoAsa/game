// ビルボード用シェーダー [shaderbillboard.h]

#ifndef SHADERBILLBOARD_H
#define	SHADERBILLBOARD_H

#include <d3d11.h>
#include <DirectXMath.h>

bool ShaderBillboard_Initialize();
void ShaderBillboard_Finalize();

void ShaderBillboard_SetWorldMatrix(const DirectX::XMMATRIX& matrix);

void ShaderBillboard_SetColor(const DirectX::XMFLOAT4& color);

struct UVParameter
{
	DirectX::XMFLOAT2 scale;
	DirectX::XMFLOAT2 translation;
};

void ShaderBillboard_SetUVParameter(const UVParameter& parameter);

void ShaderBillboard_Begin();

#endif // SHADERBILLBOARD_H
