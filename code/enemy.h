// 敵の制御、管理[enemy.h]

#ifndef ENEMY_H
#define ENEMY_H

#include <DirectXMath.h>
#include "collision.h"

class Player;

enum class EnemyState
{
    Idle,
    Alert,
    Chase,
    Ranged,
    Attack
};

enum class AlertPhase
{
    MoveToLastSeen,
    SearchAround
};

// Enemy
class Enemy
{
public:
    void Initialize(const DirectX::XMFLOAT3& position);
    void Update(double elapsed_time, Player& player);

    void Draw();
    void DepthDraw();

    bool IsPlayerInView(const Player& player) const;

    // ダメージ
    void Damage(int amount, const Player& player);
    bool IsDead() const;

    // 取得系
    const DirectX::XMFLOAT3& GetPosition() const;
    void SetPosition(const DirectX::XMFLOAT3& pos);
    int GetEnemyCount();
    EnemyState GetState() const { return m_state; }
    bool HasDetectedPlayer() const { return m_hasDetectedPlayer; }
    Enemy* GetEnemy(int index);
    int GetHP() const;
    int GetMaxHP() const;
    float GetCurrentViewRange() const;

    // 判定用
    AABB GetAABB() const;
    Sphere GetCollision() const;

    // 視界のDebugDraw
    //void DebugDrawView() const;
private:
    // 内部更新
    void UpdateLookAtPlayer(const Player& player);
    void UpdateMove(double dt, const Player& player);
    void ResolveMapCollision();
    bool IsViewBlockedByWall(const Player& player) const;
    void OnDetectPlayer(const Player& player, float boostTime);

    // Enemyの状態遷移
    void UpdateIdle(Player& player);
    void UpdateChase(double dt, Player& player);
    void UpdateAttack(double dt, Player& player);
    void UpdateRanged(double dt, Player& player);
    void UpdateAlert(double dt, Player& player);

    // Enemyの攻撃
    void TryAttack(double dt, Player& player);
    void TryShoot(double dt, Player& player);
    // EnemyのState
    EnemyState m_state{ EnemyState::Idle };
    AlertPhase m_alertPhase{ AlertPhase::MoveToLastSeen };

    // Transform
    DirectX::XMFLOAT3 m_position{};
    DirectX::XMFLOAT3 m_front{ 0.0f,0.0f,1.0f };
    DirectX::XMFLOAT3 m_velocity{};

    // Parameter
    float m_moveSpeed{ 15.0f };
    float m_stopRange = 2.5f;          // ここより近づかない
    float m_attackRange{ 3.0f };       // 攻撃できる距離
    float m_InattackRange = 9.9f;      // 再び近接攻撃遷移する距離
    float m_rangedTime = 0.0f;         // Ranged用の経過時間
    float m_rangedMin = 10.0f;         // RangedからChase
    float m_rangedMax = 19.9f;         // RangedからChase
    float m_lastRange = 20.0f;         // Chase中に撃つ距離
    bool m_isDead = false;


    // 被弾による強制発見
    bool  m_forceDetect = false;
    float m_forceDetectTimer = 0.0f;

    int   m_attackDamage{ 10 };        // 与えるダメージ
    float m_attackInterval{ 1.0f };    // 攻撃間隔
    float m_attackTimer{ 0.0f };       // クールタイム

    float m_searchYaw = 0.0f;        // 索敵用Yaw
    DirectX::XMFLOAT3 m_searchBaseFront{ 0,0,1 };
    float m_patrolYaw = 0.0f; // 周回移動用
    float m_searchSpeed = DirectX::XMConvertToRadians(120.0f); // 往復速度
    float m_searchAngle = DirectX::XMConvertToRadians(70.0f); // 振り幅

    float m_alertTime = 0.0f;          // 警戒時間
    float m_alertDuration = 2.5f;
    // Alert用
    DirectX::XMFLOAT3 m_searchCenterPos{};
    // ずらし量の範囲
    float m_searchJitterRadius = 2.0f;
    // 乱数用（シンプル）
    uint32_t m_rng = 1234567;
    // 諦め判定用
    int m_searchLoops = 0;        // 今何周目か
    int m_maxSearchLoops = 3;     // 何周で諦めるか

    DirectX::XMFLOAT3 m_lastSeenPos{}; // 最後の場所

    float m_shootInterval = 0.35f;     // 射撃間隔
    float m_shootTimer = 0.0f;         // クールタイム
    int   m_shootDamage = 5;           // 射撃ダメージ
    static constexpr float FLASH_WHITE_TIME = 0.05f; // 白フラッシュ
    static constexpr float FLASH_RED_TIME = 0.1f;    // 赤フラッシュ
    float m_damageFlashTimer = 0.0f;


    // Status
    int m_hp{};

    // enemyの視界/発見したか
    bool m_hasDetectedPlayer = false;

    float m_viewRangeBase = 0.0f;          // 通常視界
    float m_viewRangeBoostValue = 200.0f;   // ダメージを受けた時の視界
    float m_viewRangeBoostTimer = 0.0f;    // ブースト残り時間
    float m_hitReactCooldown = 0.0f;

    float m_viewRange = 30.0f;                 // 視界距離
    float m_viewAngle = DirectX::XMConvertToRadians(60.0f); // 視界角
};

#endif //ENEMY_H