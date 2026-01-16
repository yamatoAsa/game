// メッシュフィールドの作成[mesh.h]

#ifndef MESH_H
#define MESH_H
#include <d3d11.h>
#include <DirectXMath.h>

void MeshField_Initialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
void MeshField_Finalize(void);
void MeshField_Draw();


#endif //MESH_H