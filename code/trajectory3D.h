/*================================================================================================
   軌跡エフェクトの描画　[trajectory3D.h]

   Author: Kunii Michito
   Date: 2025/9/03

--------------------------------------------------------------------------------------------------
================================================================================================*/
#ifndef TRAJECTORY_3D_H
#define TRAJECTORY_3D_H

#include <DirectXMath.h>

void Trajectory3D_Initialize();
void Trajectory3D_Finalize();
void Trajectory3D_Update(double elapsed_time);
void Trajectory3D_Draw();

void Trajectory3D_Create(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT4& color, float size, double lifeTime);

#endif // TRAJECTORY_3D_H