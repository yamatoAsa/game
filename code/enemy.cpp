// 敵の制御、管理[enemy.cpp]

#include "enemy.h"
#include <DirectXMath.h>
using namespace DirectX;

#include "model.h"
#include "player.h"
#include "light.h"
#include "shader3D.h"
#include "map.h"
#include "bullet_manager.h"
#include "bullet_hit_effect.h"
#include "damage_effect.h"
#include "Audio.h"
#include "explosion_effect.h"


static constexpr float DAMPING = 6.0f;
static constexpr float TURN_SPEED = XMConvertToRadians(180);
static constexpr int MAX_ENEMY = 32;
static Enemy* g_Enemys[MAX_ENEMY]{};
static int g_EnemyCount{ 0 };
static constexpr int MAX_HP = 1000;
static const XMFLOAT4 g_LightDir = { -0.577f, -0.577f, 0.577f, 0.0f };

struct EnemyBullet
{
    XMFLOAT3 pos;
    XMFLOAT3 dir;
    float speed;
    float life;
    bool alive;
};

static uint32_t XorShift32(uint32_t& state)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

static float Rand01(uint32_t& state)
{
    return (XorShift32(state) & 0x00FFFFFF) / float(0x01000000);
}

static float RandRange(uint32_t& state, float a, float b)
{
    return a + (b - a) * Rand01(state);
}

// Model
static MODEL* g_pEnemyModel = nullptr;

void Enemy::Initialize(const XMFLOAT3& position)
{
    m_position = position;
    m_velocity = {};
    m_front = { 0.0f,0.0f,1.0f };
    m_hp = 1000;

    m_isDead = false;

    m_state = EnemyState::Idle;

    m_hasDetectedPlayer = false;
    m_viewRangeBoostTimer = 0.0f;

    m_viewRangeBase = m_viewRange;

    if (!g_pEnemyModel)
    {
        g_pEnemyModel = ModelLoad("resources/UFO.fbx", 0.5f, true);
    }
}

void Enemy::Update(double dt, Player& player)
{
    if (m_isDead)
        return;
    // ブースト減衰
    if (m_viewRangeBoostTimer > 0.0f)
    {
        m_viewRangeBoostTimer -= (float)dt;
        if (m_viewRangeBoostTimer < 0.0f) m_viewRangeBoostTimer = 0.0f;
    }

    if (m_hitReactCooldown > 0.0f)
    {
        m_hitReactCooldown -= (float)dt;
        if (m_hitReactCooldown < 0.0f) m_hitReactCooldown = 0.0f;
    }

    if (m_damageFlashTimer > 0.0f)
    {
        m_damageFlashTimer -= (float)dt;
        if (m_damageFlashTimer < 0.0f)
            m_damageFlashTimer = 0.0f;
    }

    if (IsDead()) return;

    switch (m_state)
    {
    case EnemyState::Idle:
        UpdateIdle(player);
        break;

    case EnemyState::Alert:
        UpdateAlert(dt, player);
        break;

    case EnemyState::Chase:
        UpdateChase(dt, player);
        break;

    case EnemyState::Ranged:
        UpdateRanged(dt, player);
        break;

    case EnemyState::Attack:
        UpdateAttack(dt, player);
        break;
    }

    ResolveMapCollision();
}

void Enemy::UpdateIdle(Player& player)
{
    // 視界に入ったら追跡
    if (IsPlayerInView(player))
    {
        OnDetectPlayer(player, 0.0f);
        m_state = EnemyState::Chase;
    }

    // 速度減衰
    m_velocity.x *= 0.9f;
    m_velocity.z *= 0.9f;
}

void Enemy::UpdateChase(double dt, Player& player)
{
    m_lastSeenPos = player.GetPosition();

    XMVECTOR pos = XMLoadFloat3(&m_position);
    XMVECTOR vel = XMLoadFloat3(&m_velocity);
    XMVECTOR toPlayer = XMLoadFloat3(&player.GetPosition()) - pos;

    float dist = XMVectorGetX(XMVector3Length(toPlayer));

    // 向きは常にプレイヤー
    if (dist > 0.001f)
    {
        XMVECTOR dir = toPlayer / dist;
        XMStoreFloat3(&m_front, dir);

        // 距離による移動制御
        if (dist > m_stopRange)
        {
            XMVECTOR dir = XMVector3Normalize(toPlayer);
            vel += dir * m_moveSpeed * (float)dt;
        }
        else
        {
            // 止まる
            vel = DirectX::XMVectorZero();
        }
    }

    // 攻撃遷移
    if (dist <= m_attackRange)
    {
        m_state = EnemyState::Attack; // 近接攻撃
        vel = DirectX::XMVectorZero();
    }
    // Rangedで使う
    else if (dist > m_lastRange)
    {
        TryShoot(dt, player);
    }

    // 中距離に入ったら Ranged
    if (dist <= m_rangedMax && dist >= m_rangedMin)
    {
        m_state = EnemyState::Ranged;
    }

    // 見失ったら Alert
    if (!IsPlayerInView(player))
    {
        m_state = EnemyState::Alert;
        m_alertPhase = AlertPhase::MoveToLastSeen;

        float r = m_searchJitterRadius;
        m_searchCenterPos = m_lastSeenPos;
        m_searchCenterPos.x += RandRange(m_rng, -r, +r);
        m_searchCenterPos.z += RandRange(m_rng, -r, +r);

        m_alertTime = m_alertDuration;
    }
    vel += -vel * DAMPING * (float)dt;
    pos += vel * (float)dt;

    XMStoreFloat3(&m_velocity, vel);
    XMStoreFloat3(&m_position, pos);
}


void Enemy::UpdateAttack(double dt, Player& player)
{
    XMVECTOR pos = XMLoadFloat3(&m_position);
    XMVECTOR vel = XMLoadFloat3(&m_velocity);

    XMVECTOR toPlayer =
        XMLoadFloat3(&player.GetPosition()) - pos;

    float dist = XMVectorGetX(XMVector3Length(toPlayer));

    if (dist > 0.001f)
    {
        XMVECTOR dir = XMVector3Normalize(toPlayer);
        XMStoreFloat3(&m_front, dir);
    }
    vel = XMVectorZero();

    // 射撃
    TryShoot(dt, player);

    // 近接攻撃
    TryAttack(dt, player);

    // 距離が離れたら追跡へ
    if (dist > m_attackRange + 0.3f)
    {
        m_state = EnemyState::Chase;
    }

    // 見失ったら Alert
    if (!IsPlayerInView(player))
    {
        m_state = EnemyState::Alert;
        m_alertPhase = AlertPhase::MoveToLastSeen;
        m_alertTime = m_alertDuration;
    }
    pos += vel * (float)dt;
    XMStoreFloat3(&m_position, pos);
    XMStoreFloat3(&m_velocity, vel);
}

void Enemy::UpdateRanged(double dt, Player& player)
{
    m_rangedTime += (float)dt;  // elapsed_time の代わり

    XMVECTOR pos = XMLoadFloat3(&m_position);
    XMVECTOR toPlayer = XMLoadFloat3(&player.GetPosition()) - pos;

    float dist = XMVectorGetX(XMVector3Length(toPlayer));
    if (dist < 0.001f) return;

    // 向きはプレイヤー
    XMVECTOR front = XMVector3Normalize(toPlayer);
    XMStoreFloat3(&m_front, front);

    // 横移動
    XMVECTOR up = XMVectorSet(0, 1, 0, 0);
    XMVECTOR right = XMVector3Normalize(XMVector3Cross(up, front));

    float strafe = sinf(m_rangedTime * 2.0f);
    XMVECTOR vel = right * strafe * (m_moveSpeed * 0.6f);

    pos += vel * (float)dt;

    // 射撃
    TryShoot(dt, player);

    // 近づいたら近接
    if (dist <= m_InattackRange)
        m_state = EnemyState::Attack;
    // 遠くなったら追跡
    else if (dist > m_rangedMax)
        m_state = EnemyState::Chase;

    XMStoreFloat3(&m_position, pos);
}





void Enemy::UpdateAlert(double dt, Player& player)
{
    // 再発見したら即追跡
    if (IsPlayerInView(player))
    {
        OnDetectPlayer(player, 0.0f);
        return;
    }

    XMVECTOR pos = XMLoadFloat3(&m_position);
    XMVECTOR vel = XMLoadFloat3(&m_velocity);

    constexpr float ARRIVE_RADIUS = 0.8f;
    float arriveSq = ARRIVE_RADIUS * ARRIVE_RADIUS;

    // 最後に見た位置へ移動
    if (m_alertPhase == AlertPhase::MoveToLastSeen)
    {
        XMVECTOR target = XMLoadFloat3(&m_lastSeenPos);
        XMVECTOR toTarget = target - pos;

        float dist = XMVectorGetX(XMVector3Length(toTarget));

        // 移動速度
        constexpr float ALERT_MOVE_SPEED = 3.0f; // units / second

        // 探索中心をランダムにずらす
        float r = m_searchJitterRadius;
        m_searchCenterPos = m_lastSeenPos;
        m_searchCenterPos.x += RandRange(m_rng, -r, +r);
        m_searchCenterPos.z += RandRange(m_rng, -r, +r);

        // 探索回数初期化
        m_searchLoops = 0;

        if (dist > 0.001f)
        {
            XMVECTOR dir = toTarget / dist; // Normalize
            XMStoreFloat3(&m_front, dir);

            // 一定速度で前進
            float move = ALERT_MOVE_SPEED * (float)dt;

            if (move >= dist)
            {
                // 到達
                pos = target;
            }
            else
            {
                pos += dir * move;
            }
        }

        // 到達判定
        if (dist <= ARRIVE_RADIUS)
        {
            m_alertPhase = AlertPhase::SearchAround;
            m_searchYaw = 0.0f;
            m_patrolYaw = 0.0f;
            m_searchBaseFront = m_front;
            m_alertTime = m_alertDuration;

            vel = XMVectorZero();
        }
    }
    else // SearchAround
    {
        // 円周移動
        m_patrolYaw += XMConvertToRadians(40.0f) * (float)dt;

        if (m_patrolYaw >= XM_2PI)
        {
            m_patrolYaw -= XM_2PI;
            m_searchLoops++;

            float r = m_searchJitterRadius;
            m_searchCenterPos = m_lastSeenPos;
            m_searchCenterPos.x += RandRange(m_rng, -r, +r);
            m_searchCenterPos.z += RandRange(m_rng, -r, +r);

            if (m_searchLoops >= m_maxSearchLoops)
            {
                m_state = EnemyState::Idle;
                m_velocity = {};
                return;
            }
        }

        float patrolRadius = 1.5f;
        XMVECTOR center = XMLoadFloat3(&m_searchCenterPos);

        XMFLOAT3 offset =
        {
            cosf(m_patrolYaw) * patrolRadius,
            0.0f,
            sinf(m_patrolYaw) * patrolRadius
        };

        XMVECTOR targetPos = center + XMLoadFloat3(&offset);
        XMVECTOR toTarget = targetPos - pos;

        if (XMVectorGetX(XMVector3LengthSq(toTarget)) > 0.01f)
        {
            XMVECTOR dir = XMVector3Normalize(toTarget);
            pos += dir * 1.2f * (float)dt;
        }

        // 首振り
        m_searchYaw += m_searchSpeed * (float)dt;
        float swing = sinf(m_searchYaw) * m_searchAngle;

        XMVECTOR baseDir = XMLoadFloat3(&m_searchBaseFront);
        XMMATRIX rot = XMMatrixRotationY(swing);
        XMVECTOR look = XMVector3Normalize(
            XMVector3TransformNormal(baseDir, rot)
        );

        XMStoreFloat3(&m_front, look);
    }
    XMStoreFloat3(&m_position, pos);
    XMStoreFloat3(&m_velocity, vel);
}

void Enemy::UpdateLookAtPlayer(const Player& player)
{
    XMVECTOR toPlayer =
        XMLoadFloat3(&player.GetPosition()) -
        XMLoadFloat3(&m_position);

    toPlayer = XMVector3Normalize(toPlayer);
    XMStoreFloat3(&m_front, toPlayer);
}


void Enemy::UpdateMove(double dt, const Player& player)
{
    XMVECTOR pos = XMLoadFloat3(&m_position);
    XMVECTOR vel = XMLoadFloat3(&m_velocity);

    XMVECTOR toPlayer =
        XMLoadFloat3(&player.GetPosition()) -
        XMLoadFloat3(&m_position);

    float distSq = XMVectorGetX(XMVector3LengthSq(toPlayer));

    // 一定距離より遠ければ近づく
    if (distSq > m_attackRange * m_attackRange)
    {
        XMVECTOR dir = XMVector3Normalize(toPlayer);
        vel += dir * m_moveSpeed * (float)dt;
    }

    vel += -vel * DAMPING * (float)dt;
    pos += vel * (float)dt;

    XMStoreFloat3(&m_position, pos);
    XMStoreFloat3(&m_velocity, vel);
}

void Enemy::ResolveMapCollision()
{
    if (IsDead())
        return;

    XMVECTOR pos = XMLoadFloat3(&m_position);
    XMVECTOR vel = XMLoadFloat3(&m_velocity);

    for (int i = 0; i < Map_GetObjectCount(); ++i)
    {
        AABB enemy = GetAABB();
        AABB object = Map_GetObject(i)->Collision;

        Hit hit = Collision_IsHitAABB(object, enemy);
        if (!hit.isHit) continue;

        // 床
        if (hit.normal.y > 0.0f)
        {
            pos = XMVectorSetY(pos, object.max.y);
            vel = XMVectorSetY(vel, 0.0f);
        }

        // 天井
        if (hit.normal.y < 0.0f)
        {
            pos = XMVectorSetY(pos, object.min.y - 2.0f);
            vel = XMVectorSetY(vel, 0.0f);
        }

        // 壁X
        if (hit.normal.x > 0.0f)
        {
            pos = XMVectorSetX(pos, object.max.x + 1.0f);
            vel = XMVectorSetX(vel, 0.0f);
        }
        else if (hit.normal.x < 0.0f)
        {
            pos = XMVectorSetX(pos, object.min.x - 1.0f);
            vel = XMVectorSetX(vel, 0.0f);
        }

        // 壁Z
        if (hit.normal.z > 0.0f)
        {
            pos = XMVectorSetZ(pos, object.max.z + 1.0f);
            vel = XMVectorSetZ(vel, 0.0f);
        }
        else if (hit.normal.z < 0.0f)
        {
            pos = XMVectorSetZ(pos, object.min.z - 1.0f);
            vel = XMVectorSetZ(vel, 0.0f);
        }
    }

    XMStoreFloat3(&m_position, pos);
    XMStoreFloat3(&m_velocity, vel);
}


bool Enemy::IsViewBlockedByWall(const Player& player) const
{
    XMFLOAT3 start =
    {
        m_position.x,
        m_position.y + 1.0f, // 敵の目線
        m_position.z
    };

    XMFLOAT3 end =
    {
        player.GetPosition().x,
        player.GetPosition().y + 1.0f, // プレイヤーの目線
        player.GetPosition().z
    };

    // マップ全オブジェクトと Ray 判定
    for (int i = 0; i < Map_GetObjectCount(); ++i)
    {
        const AABB& wall = Map_GetObject(i)->Collision;

        if (Collision_IsHitSegmentAABB(start, end, wall))
        {
            return true; // 壁に遮られた
        }
    }

    return false; // 遮蔽物なし
}

void Enemy::OnDetectPlayer(const Player& player, float boostTime)
{
    m_hasDetectedPlayer = true;

    m_lastSeenPos = player.GetPosition();
    m_state = EnemyState::Chase;

    // 視界ブースト
    m_viewRangeBoostTimer = boostTime;
}



void Enemy::Draw()
{
    if (IsDead()) return;

    Light_SetSpecularWorld(m_position, 4.0f, { 0.3f,0.2f,0.2f,1.0f });

    float angle = -atan2f(m_front.z, m_front.x) + XMConvertToRadians(270);
    XMMATRIX world =
        XMMatrixRotationY(angle) *
        XMMatrixTranslation(m_position.x, m_position.y + 1.0f, m_position.z);

    Shader3D_SetWorldMatrix(world);

    if (m_damageFlashTimer > FLASH_RED_TIME)
    {
        // 白フラッシュ
        Light_SetDirectionalWorld(g_LightDir, { 1.0f, 1.0f, 1.0f, 1.0f });
    }
    else if (m_damageFlashTimer > 0.0f)
    {
        // 赤フラッシュ
        Light_SetDirectionalWorld(g_LightDir, { 1.0f, 0.2f, 0.2f, 1.0f });
    }

    ModelDraw(g_pEnemyModel, world);

    XMFLOAT4 normal = { 1.0f, 0.9f, 0.7f, 1.0f };
    Light_SetDirectionalWorld(
        g_LightDir,
        normal
    );
}

void Enemy::DepthDraw()
{
    if (IsDead()) return;

    float angle = -atan2f(m_front.z, m_front.x) + XMConvertToRadians(270);
    XMMATRIX world =
        XMMatrixRotationY(angle) *
        XMMatrixTranslation(m_position.x, m_position.y + 1.0f, m_position.z);

    ModelDepthDraw(g_pEnemyModel, world);
}

void Enemy::Damage(int amount, const Player& player)
{
    if (m_isDead) return;
    m_hp -= amount;
    if (m_hp <= 0)
    {
        m_hp = 0;
        m_isDead = true;

        DirectX::XMFLOAT3 effectPos = m_position;
        effectPos.y += 3.0f;

        ExplosionEffect_Play(effectPos);
        PlayAudio(g_SE_EXPLOSION, false);
        return;
    }

    if (m_hp < 0) m_hp = 0;
    // フラッシュ開始
    m_damageFlashTimer = FLASH_WHITE_TIME + FLASH_RED_TIME;

    if (m_hitReactCooldown > 0.0f)
        return;

    // まだ発見してない or Alert中なら、被弾で追跡へ
    if ((m_state == EnemyState::Idle || m_state == EnemyState::Alert) && !m_hasDetectedPlayer)
    {
        OnDetectPlayer(player, 2.0f);      // 2秒だけ視界増幅
        m_hitReactCooldown = 0.5f;
    }
    else if (m_state == EnemyState::Alert)
    {
        m_lastSeenPos = player.GetPosition();
        m_state = EnemyState::Chase;
        m_viewRangeBoostTimer = 2.0f;
        m_hitReactCooldown = 0.5f;
    }
}

bool Enemy::IsDead() const
{
    return m_isDead;
}

const DirectX::XMFLOAT3& Enemy::GetPosition() const
{
    return m_position;
}

void Enemy::SetPosition(const DirectX::XMFLOAT3& pos)
{
    m_position = pos;
}

int Enemy::GetEnemyCount()
{
    return g_EnemyCount;
}

Enemy* Enemy::GetEnemy(int index)
{
    return nullptr;
}

int Enemy::GetHP() const
{
    return m_hp;
}

int Enemy::GetMaxHP() const
{
    return MAX_HP;
}

float Enemy::GetCurrentViewRange() const
{
    return (m_viewRangeBoostTimer > 0.0f) ? m_viewRangeBoostValue : m_viewRangeBase;
}

AABB Enemy::GetAABB() const
{
    return
    {
        { m_position.x - 2.0f, m_position.y + 3.5f,     m_position.z - 2.0f },
        { m_position.x + 2.0f, m_position.y + 1.5f, m_position.z + 2.0f }
    };
}

Sphere Enemy::GetCollision() const
{
    return { m_position, 1.0f };
}

void Enemy::TryAttack(double dt, Player& player)
{
    // クールタイム更新
    if (m_attackTimer > 0.0f)
    {
        m_attackTimer -= (float)dt;
        return;
    }

    if (player.IsInvincible())
        return;

    // Player との距離チェック
    XMVECTOR toPlayer =
        XMLoadFloat3(&player.GetPosition()) -
        XMLoadFloat3(&m_position);

    float distSq = XMVectorGetX(XMVector3LengthSq(toPlayer));
    float rangeSq = m_attackRange * m_attackRange;

    if (distSq <= rangeSq)
    {
        //（敵→プレイヤー）
        XMVECTOR dir = XMVector3Normalize(toPlayer);
        XMFLOAT3 knockDir;
        XMStoreFloat3(&knockDir, dir);

        // 攻撃成功
        player.Damage(m_attackDamage, knockDir);  // Playerにダメージ

        player.ApplyKnockback(knockDir, 6.0f);

        m_attackTimer = m_attackInterval;
    }
}

void Enemy::TryShoot(double dt, Player& player)
{
    m_shootTimer -= (float)dt;
    if (m_shootTimer > 0.0f) return;

    // 近すぎたら撃たない（近接優先）
    XMVECTOR toPlayer =
        XMLoadFloat3(&player.GetPosition()) -
        XMLoadFloat3(&m_position);

    float dist = XMVectorGetX(XMVector3Length(toPlayer));

    if (dist < m_attackRange + 1.0f)
        return;

    // 視界に入ってないなら撃たない
    if (!IsPlayerInView(player)) return;

    // 発射位置
    XMFLOAT3 start =
    {
        m_position.x,
        m_position.y + 1.2f,
        m_position.z
    };

    // 発射方向（敵 → プレイヤー）
    XMFLOAT3 dir =
    {
        player.GetPosition().x - start.x,
        player.GetPosition().y + 1.0f - start.y,
        player.GetPosition().z - start.z
    };

    float len = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    if (len < 0.0001f)
        return;

    dir.x /= len;
    dir.y /= len;
    dir.z /= len;

    // 壁チェック
    XMFLOAT3 end =
    {
        start.x + dir.x * m_viewRange,
        start.y + dir.y * m_viewRange,
        start.z + dir.z * m_viewRange
    };

    // 弾を発射
    Bullet_FireEnemy(start, dir);
    PlayAudio(g_SE_SHOT2, false);
    m_shootTimer = m_shootInterval;
}


bool Enemy::IsPlayerInView(const Player& player) const
{
    // 敵 → プレイヤー方向
    XMVECTOR toPlayer = XMLoadFloat3(&player.GetPosition()) - XMLoadFloat3(&m_position);

    float distSq = XMVectorGetX(XMVector3LengthSq(toPlayer));

    float view = GetCurrentViewRange();
    // 距離チェック
    if (distSq > view * view)
        return false;

    // 正規化
    toPlayer = XMVector3Normalize(toPlayer);

    // cos(視界角) 
    XMVECTOR front = XMLoadFloat3(&m_front);
    float dot = XMVectorGetX(XMVector3Dot(front, toPlayer));
    float limit = cosf(m_viewAngle);

    if (dot < limit)
        return false;

    // 遮蔽物があるか
    if (IsViewBlockedByWall(player))
        return false;

    return true;
}
