//プレイヤー制御 [player.h]

#ifndef PLAYER_H
#define PLAYER_H

#include "direct3d.h"
#include <DirectXMath.h>
#include "collision.h"
#include "weapon.h"
#include "barrier3D.h"

enum class FireMode
{
    SemiAuto,
    FullAuto
};

// Player（操作・移動・状態管理）
class Player
{
public:
    // 初期化・更新・描画
    void Initialize(const DirectX::XMFLOAT3& position);
    void Update(double elapsed_time);
    void UpdateBarrier(double elapsed_time);
    void Draw();
    void DepthDraw();
    bool IsAiming() const; // エイム
    bool IsGuarding() const { return m_isGuarding; } // ガード
    void TriggerGuardEffect();

    FireMode m_fireMode = FireMode::SemiAuto;
    // セミオート用
    bool m_prevLeftButton = false;
    
    // 取得系
    const DirectX::XMFLOAT3& GetPosition() const;
    void SetPosition(const DirectX::XMFLOAT3& pos);
    const DirectX::XMFLOAT3& GetFront() const;
    const float GetYaw() const;
    const float GetPitch() const;
    AABB GetAABB() const;
    int GetHP() const;
    int GetMaxHP() const;

    // ダメージ、被弾後の無敵時間、ノックバック、倒されたか
    void Damage(int amount, const DirectX::XMFLOAT3& attackDir);
    bool IsInvincible() const { return m_invincibleTimer > 0.0f; }
    void ApplyKnockback(const DirectX::XMFLOAT3& dir, float power);
    bool IsDead() const;

private:
    Barrier3D m_barrier;
    // 内部更新処理
    void UpdateInput(double dt);
    void UpdateMove(double dt);
    void ApplyGravity(double dt);
    void ResolveMapCollision();

    // Transform
    DirectX::XMFLOAT3 m_position{};
    DirectX::XMFLOAT3 m_velocity{};
    DirectX::XMFLOAT3 m_front{ 0.0f, 0.0f, 1.0f };

    // 向き制御用
    float m_yaw = 0.0f; // 左右回転（ラジアン）
    float m_pitch = 0.0f; // 上下回転（ラジアン）

    // State
    bool m_isJump = false;
    bool m_isAiming = false;
    bool m_isGuarding = false;
    bool isSprint = false;

    // Status
    int m_hp{ 100 };
    float m_knockbackTimer = 0.0f;
    float m_invincibleTimer = 0.0f;   // 無敵時間
    float m_blinkTimer = 0.0f;        // 点滅用
    float m_guardFlashTimer = 0.0f;   // ガードの点滅
};

AABB Player_ConvertPositionToAABB(const DirectX::XMVECTOR& position);

extern Player g_Player;

#endif //PLAYER_H