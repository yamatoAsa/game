#include "bullet_manager.h"
#include "bullet.h"
#include "player.h"
#include "enemy.h"
#include "map.h"
#include "bullet_hit_effect.h"
#include "collision.h"
#include "Audio.h"
using namespace DirectX;

constexpr int MAX_BULLETS = 128;
static Bullet g_PlayerBullets[MAX_BULLETS];
static Bullet g_EnemyBullets[MAX_BULLETS];

void BulletManager_Initialize()
{
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        g_PlayerBullets[i].Kill();
        g_EnemyBullets[i].Kill();
    }
}

static void FireInternal(Bullet* bullets, const XMFLOAT3& pos, const XMFLOAT3& dir)
{
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        if (!bullets[i].IsAlive())
        {
            bullets[i].Initialize(pos, dir);
            return;
        }
    }
}


void Bullet_FirePlayer(const XMFLOAT3& pos, const XMFLOAT3& dir)
{
    FireInternal(g_PlayerBullets, pos, dir);
}

void Bullet_FireEnemy(const XMFLOAT3& pos, const XMFLOAT3& dir)
{
    FireInternal(g_EnemyBullets, pos, dir);
}

void BulletManager_Update(double dt, Player& player, Enemy& enemy)
{
    // Player Bullets
    for (auto& b : g_PlayerBullets)
    {
        if (!b.IsAlive()) continue;

        b.Update(dt);

        const XMFLOAT3& prev = b.GetPrevPosition();
        const XMFLOAT3& curr = b.GetPosition();

        // Enemy
        if (!enemy.IsDead() &&
            Collision_IsHitSegmentAABB(prev, curr, enemy.GetAABB()))
        {
            enemy.Damage(5, g_Player);
            PlayAudio(g_SE_HIT, false);
            BulletHitEffect_Create(curr);
            b.Kill();
            continue;
        }

        // Map
        for (int i = 0; i < Map_GetObjectCount(); ++i)
        {
            if (Collision_IsHitSegmentAABB(prev, curr, Map_GetObject(i)->Collision))
            {
                BulletHitEffect_Create(curr);
                b.Kill();
                break;
            }
        }
    }

    // Enemy Bullets
    for (auto& b : g_EnemyBullets)
    {
        if (!b.IsAlive()) continue;

        b.Update(dt);

        const XMFLOAT3& prev = b.GetPrevPosition();
        const XMFLOAT3& curr = b.GetPosition();

        // Player ÉqÉbÉgÅiìGíeÅj
        if (!player.IsInvincible() &&
            Collision_IsHitSegmentAABB(prev, curr, player.GetAABB()))
        {
            XMFLOAT3 attackDir =
            {
                b.GetDirection().x,
                b.GetDirection().y,
                b.GetDirection().z
            };

            player.Damage(10, attackDir);

            // SE
            PlayAudio(g_SE_HIT, false);
            BulletHitEffect_Create(curr);
            b.Kill();
            continue;
        }

        // Map ÉqÉbÉg
        for (int i = 0; i < Map_GetObjectCount(); ++i)
        {
            if (Collision_IsHitSegmentAABB(prev, curr, Map_GetObject(i)->Collision))
            {
                PlayAudio(g_SE_HIT, false);
                BulletHitEffect_Create(curr);
                b.Kill();
                break;
            }
        }
    }
}

void BulletManager_Draw()
{
    for (auto& b : g_PlayerBullets) if (b.IsAlive()) b.Draw();
    for (auto& b : g_EnemyBullets)  if (b.IsAlive()) b.Draw();
}

