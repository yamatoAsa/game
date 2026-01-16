// ïêäÌÇÃä«óù[weapon.h]

#ifndef WEAPON_H
#define WEAPON_H

#include <DirectXMath.h>
#include <vector>
#include "bullet.h"

class Weapon
{
public:
    void Initialize();
    void Update(double dt);

    void Fire(
        const DirectX::XMFLOAT3& pos,
        const DirectX::XMFLOAT3& dir
    );

private:
    float m_fireCooldown = 0.0f;
};

extern Weapon g_Weapon;

#endif // WEAPON_H
