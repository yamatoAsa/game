// •Ší‚ÌŠÇ—[weapon.cpp]

#include "weapon.h"
#include <DirectXMath.h>
#include "bullet_manager.h"
using namespace DirectX;

#include "enemy.h"
#include "bullet_hit_effect.h"
#include "trajectory3D.h"
#include "key_logger.h"
#include "player.h"
#include "model.h"
#include "shader3D.h"
#include "Audio.h"

static MODEL* g_pBulletModel = nullptr;

Weapon g_Weapon;

void Weapon::Initialize()
{
    m_fireCooldown = 0.0f;
}

void Weapon::Update(double dt)
{
    if (m_fireCooldown > 0.0f)m_fireCooldown -= (float)dt;

}

void Weapon::Fire(const XMFLOAT3& pos,const XMFLOAT3& dir)
{
    if (m_fireCooldown > 0.0f)
    return;

    Bullet_FirePlayer(pos, dir);
    PlayAudio(g_SE_SHOT, false);
    m_fireCooldown = 0.1f; // ˜AËŠÔŠu
}
