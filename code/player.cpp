// プレイヤー制御 [player.cpp]

#include "player.h"
#include <DirectXMath.h>
#include <algorithm>
using namespace DirectX;
#include "model.h"
#include "key_logger.h"
#include "mouse.h"
#include "light.h"
#include "Camera.h"
#include "playercamera.h"
#include "Cube.h"
#include "map.h"
#include "bullet.h"
#include "shader_depth.h"
#include "circle_shadow.h"
#include "weapon.h"
#include "damage_effect.h"
#include "shader3D.h"
#include "debug_text.h"
#include "Audio.h"


static constexpr float MOVE_FORCE = {48.0f}; // 移動の力
static constexpr float DAMPING = {8.0f};	   // 抵抗
static constexpr float JUMP_POWER = 15.0f; // ジャンプ力
static constexpr float GRAVITY = -9.8f;	   // 重力
static constexpr float AIM_MOVESPEED = MOVE_FORCE / DAMPING / 2.0f; // 移動の力
static constexpr float SPRINT_SPEED = MOVE_FORCE / DAMPING * 2.0f; // 移動の力
static constexpr int MAX_HP = 100;

// Model
static MODEL* g_pPlayerModel = nullptr;

void Player::Initialize(const XMFLOAT3& position)
{
	m_barrier.Initialize();

	Mouse_SetMode(MOUSE_POSITION_MODE_RELATIVE);
	Mouse_SetVisible(false);

	m_position = position;
	m_velocity = {};
	m_yaw = 0.0f;
	m_pitch = 0.0f;
	m_front = { 0.0f,0.0f,1.0f };

	m_isJump = false;
	m_isAiming = false;
	m_hp = 100;

	// プレイヤーモデル
	g_pPlayerModel = ModelLoad("resources/Ship.fbx",0.001f);
}

void Player::Update(double dt)
{

	if (m_guardFlashTimer > 0.0f)
	{
		m_guardFlashTimer -= (float)dt;
		if (m_guardFlashTimer < 0.0f)
			m_guardFlashTimer = 0.0f;
	}

	if (m_knockbackTimer > 0.0f)
	{
		m_knockbackTimer -= (float)dt;

		// ノックバック中は入力無効
		XMVECTOR pos = XMLoadFloat3(&m_position);
		XMVECTOR vel = XMLoadFloat3(&m_velocity);

		vel += -vel * 8.0f * (float)dt; // 減衰
		pos += vel * (float)dt;

		XMStoreFloat3(&m_velocity, vel);
		XMStoreFloat3(&m_position, pos);
		return;
	}

	if (m_invincibleTimer > 0.0f)
	{
		m_invincibleTimer -= (float)dt;
		m_blinkTimer += (float)dt;

		if (m_invincibleTimer < 0.0f)
			m_invincibleTimer = 0.0f;
	}

	UpdateInput(dt);
	ApplyGravity(dt);
	UpdateMove(dt);
	ResolveMapCollision();
}

void Player::UpdateBarrier(double elapsed_time)
{
	XMFLOAT3 front = m_isAiming
		? g_PlayerCamera.GetFront()
		: m_front;

	m_barrier.Update(
		elapsed_time,
		m_isGuarding,
		m_isAiming,
		m_position,
		front
	);

}

AABB Player_ConvertPositionToAABB(const XMVECTOR& position)
{
	AABB aabb;
	XMStoreFloat3(&aabb.min, position - XMVECTOR{ 1.0f,0.0f,1.0f });
	XMStoreFloat3(&aabb.max, position + XMVECTOR{ 1.0f,2.0f,1.0f });
	return aabb;
}

void Player::UpdateInput(double dt)
{
	bool isSprint = KeyLogger_IsPressed(KK_LEFTSHIFT) && !m_isAiming;
	float moveSpeed = MOVE_FORCE / DAMPING;
	
	// マウス入力
	Mouse_State ms{};
	Mouse_GetState(&ms);
	
	const float sens = 0.0025f;
	
	m_yaw += ms.x * sens;   // マウス右
	m_pitch -= ms.y * sens;   // マウス上
	
	// 射撃モード切り替え
	if (KeyLogger_IsTrigger(KK_R))
	{
		if (m_fireMode == FireMode::SemiAuto)
			m_fireMode = FireMode::FullAuto;
		else
			m_fireMode = FireMode::SemiAuto;
	}

	// エイムした時の移動速度と走りの移動速度
	if (m_isAiming)
	{
		moveSpeed = AIM_MOVESPEED;
	}
	else if (isSprint)
	{
		moveSpeed = SPRINT_SPEED;
	}
	
	// 上下制限
	m_pitch = std::min(XMConvertToRadians(80.0f),std::max(m_pitch,-XMConvertToRadians(80.0f)));
	
	// yaw から前方向を計算
	m_front =
	{
		sinf(m_yaw),
		0.0f,
		cosf(m_yaw)
	};
	
	XMVECTOR front = XMVector3Normalize(XMLoadFloat3(&m_front));
	XMStoreFloat3(&m_front, front);
	
	// エイム判定（右クリック）
	m_isAiming = ms.rightButton;

	// ガード（Gキー押しっぱなし）
	m_isGuarding = KeyLogger_IsPressed(KK_G);
	
	// 移動入力（カメラ基準）
	XMVECTOR dir = XMVectorZero();
	
	XMVECTOR forward = XMLoadFloat3(&m_front);
	XMVECTOR right = XMVector3Normalize(XMVector3Cross(forward, XMVectorSet(0, 1, 0, 0)));
	
	if (KeyLogger_IsPressed(KK_W)) dir += forward;
	if (KeyLogger_IsPressed(KK_A)) dir += right;
	if (KeyLogger_IsPressed(KK_S)) dir -= forward;
	if (KeyLogger_IsPressed(KK_D)) dir -= right;
	
	if (XMVectorGetX(XMVector3LengthSq(dir)) > 0.0f)
	{
		dir = XMVector3Normalize(dir);
	
		XMFLOAT3 vel = m_velocity;
		vel.x = XMVectorGetX(dir) * moveSpeed;
		vel.z = XMVectorGetZ(dir) * moveSpeed;
		m_velocity = vel;
	}
	
	// ジャンプ
	if (KeyLogger_IsTrigger(KK_J) && !m_isJump)
	{
		m_velocity.y += JUMP_POWER;
		m_isJump = true;
	}

	// 押した瞬間だけ true
	bool trigger = (ms.leftButton && !m_prevLeftButton);

	bool fire = false;

	// 射撃
	// セミオート
	if (m_fireMode == FireMode::SemiAuto)
	{
		// 押した瞬間だけ
		if (ms.leftButton && !m_prevLeftButton)
		{
			fire = true;
		}
	}
	else // FullAuto
	{
		if (ms.leftButton)
		{
			fire = true;
		}
	}
	m_prevLeftButton = ms.leftButton;

	if (fire)
	{
		XMFLOAT3 muzzlePos =
		{
			m_position.x,
			m_position.y + 1.0f,
			m_position.z
		};

		g_Weapon.Fire(
			muzzlePos,
			g_PlayerCamera.GetFront()
		);
	}
}

void Player::ApplyGravity(double dt)
{
	m_velocity.y += GRAVITY * (float)dt;
}

void Player::UpdateMove(double dt)
{
	XMVECTOR pos = XMLoadFloat3(&m_position);
	XMVECTOR vel = XMLoadFloat3(&m_velocity);

	vel += -vel * DAMPING * (float)dt;
	pos += vel * (float)dt;

	XMStoreFloat3(&m_position, pos);
	XMStoreFloat3(&m_velocity, vel);
}

void Player::ResolveMapCollision()
{
	XMVECTOR pos = XMLoadFloat3(&m_position);
	XMVECTOR vel = XMLoadFloat3(&m_velocity);

	for (int i = 0; i < Map_GetObjectCount(); ++i)
	{
		AABB player = Player_ConvertPositionToAABB(pos);
		AABB object = Map_GetObject(i)->Collision;

		Hit hit = Collision_IsHitAABB(object, player);
		if (!hit.isHit) continue;

		// 床
		if (hit.normal.y > 0.0f && XMVectorGetY(vel) <= 0.0f)
		{
			pos = XMVectorSetY(pos, object.max.y);
			vel = XMVectorSetY(vel, 0.0f);
			m_isJump = false;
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


void Player::Draw()
{
	m_barrier.Draw();

	if (m_isAiming)
	{
		// エイム時はモデルを描かない
		return;
	}

	bool visible = true;

	if (IsInvincible())
	{
		// 点滅
		visible = ((int)(m_blinkTimer * 10.0f) % 2) == 0;
	}

	if (!visible)
		return; // 描画しない（点滅）

	XMFLOAT4 color = { 1,1,1,1 };

	// ガード中は青白く
	if (m_guardFlashTimer > 0.0f)
	{
		color = { 0.3f, 0.8f, 1.0f, 1.0f };
	}

	Light_SetSpecularWorld(m_position, 4.0f, { 0.3f,0.3f,0.3f,1.0f });

	float angle = -atan2f(m_front.z, m_front.x) + XMConvertToRadians(270);

	XMMATRIX world = XMMatrixRotationY(angle) * XMMatrixTranslation(m_position.x, m_position.y + 1.0f, m_position.z);

	Shader3D_SetWorldMatrix(world);

	ModelDraw(g_pPlayerModel, world);

	CircleShadow_Draw(m_position);
}

void Player::DepthDraw()
{
	float angle = -atan2f(m_front.z, m_front.x) + XMConvertToRadians(270);

	XMMATRIX world = XMMatrixRotationY(angle) * XMMatrixTranslation(m_position.x, m_position.y + 1.0f, m_position.z);

	ModelDepthDraw(g_pPlayerModel, world);
}

bool Player::IsAiming() const
{
	return m_isAiming;
}

void Player::TriggerGuardEffect()
{
	// SE
	PlayAudio(g_SE_GUARD, false);

	// フラッシュ用タイマー
	m_guardFlashTimer = 0.15f;
}

const XMFLOAT3& Player::GetPosition() const
{
	return m_position;
}

void Player::SetPosition(const XMFLOAT3& pos)
{
	m_position = pos;
}


const XMFLOAT3& Player::GetFront() const
{
	return m_front;
}

const float Player::GetYaw() const
{
	return m_yaw;
}

const float Player::GetPitch() const
{
	return m_pitch;
}

AABB Player::GetAABB() const
{
	return
	{
		{ m_position.x - 1.0f, m_position.y,     m_position.z - 1.0f },
		{ m_position.x + 1.0f, m_position.y + 2.0f, m_position.z + 1.0f }
	};
}

int Player::GetHP() const
{
	return m_hp;
}

int Player::GetMaxHP() const
{
	return MAX_HP;
}

void Player::Damage(int amount, const XMFLOAT3& attackDir)
{

	// 無敵
	if (IsInvincible())
		return;

	// ガード
	if (m_isGuarding)
	{
		XMVECTOR front = XMLoadFloat3(&m_front);
		XMVECTOR atk = XMLoadFloat3(&attackDir);

		front = XMVector3Normalize(front);
		atk = XMVector3Normalize(atk);

		float dot = XMVectorGetX(XMVector3Dot(front, -atk));

		// 正面60度以内ならガード成功
		if (dot > cosf(XMConvertToRadians(60.0f)))
		{
			TriggerGuardEffect();
			return; // ガード成功
		}
	}

	m_hp -= amount;
	if (m_hp < 0) m_hp = 0;

	// 無敵
	m_invincibleTimer = 1.0f;   // 無敵時間（秒）
	m_blinkTimer = 0.0f;

	g_DamageEffect.Trigger();
}

void Player::ApplyKnockback(const XMFLOAT3& dir, float power)
{
	// ガード中はノックバック無効
	if (m_isGuarding)
		return;
	m_velocity.x = dir.x * power;
	m_velocity.z = dir.z * power;

	m_knockbackTimer = 0.2f; // 0.2秒硬直
}


bool Player::IsDead() const
{
	return m_hp <= 0;
}
