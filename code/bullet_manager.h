//íeä€ÇÃèàóù[bullet_manager.h]

#ifndef BULLET_MANAGER_H
#define BULLET_MANAGER_H

#include <DirectXMath.h>

class Player;
class Enemy;

void BulletManager_Initialize();
void BulletManager_Update(double dt, Player& player, Enemy& enemy);
void BulletManager_Draw();

// î≠éÀ
void Bullet_FirePlayer(const DirectX::XMFLOAT3& pos, const DirectX::XMFLOAT3& dir);
void Bullet_FireEnemy(const DirectX::XMFLOAT3& pos, const DirectX::XMFLOAT3& dir);

#endif // BULLET_MANAGER_H