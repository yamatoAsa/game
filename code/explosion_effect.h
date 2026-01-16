//敵破壊エフェクト [explosion_effect.h]

#include <DirectXMath.h>

#ifndef EXPLOSION_EFFECT_H
#define EXPLOSION_EFFECT_H

void ExplosionEffect_Initialize();
void ExplosionEffect_Update();
void ExplosionEffect_Draw();
void ExplosionEffect_Play(const DirectX::XMFLOAT3& pos);

#endif // EXPLOSION_EFFECT_H