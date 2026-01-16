//íeä€ÇÃèàóù[bullet.cpp]

#include "bullet.h"
#include "model.h"
#include "Cube.h"
#include "shader3D.h"
#include "trajectory3D.h"
using namespace DirectX;

static MODEL* g_pBulletModel = nullptr;

void Bullet::Initialize(const XMFLOAT3& pos, const XMFLOAT3& dir)
{
	m_position = pos;
	m_prevPosition = pos;
	m_dir = dir;

	const float speed = 40.0f;
	m_velocity =
	{
		dir.x * speed,
		dir.y * speed,
		dir.z * speed
	};

	m_life = 3.0f; // 3ïbÇ≈è¡Ç¶ÇÈ
	m_alive = true;
	g_pBulletModel = ModelLoad("resources/Bullet.fbx", 0.001f);
}

void Bullet::Update(double dt)
{
	if (!m_alive) return;

	m_prevPosition = m_position;

	m_position.x += m_velocity.x * (float)dt;
	m_position.y += m_velocity.y * (float)dt;
	m_position.z += m_velocity.z * (float)dt;

	Trajectory3D_Create(m_position,{ 1.0f, 0.0f, 0.0f, 0.8f },0.5f,1.0f);

	m_life -= (float)dt;
	if (m_life <= 0.0f)
		m_alive = false;
}

void Bullet::Draw()
{
	if (!m_alive) return;

	// êiçsï˚å¸
	XMFLOAT3 dir = m_velocity;

	float yaw = atan2f(dir.x, dir.z);
	float pitch = atan2f(
		dir.y,
		sqrtf(dir.x * dir.x + dir.z * dir.z)
	);

	XMMATRIX world =
		XMMatrixRotationX(-pitch) *   // è„â∫
		XMMatrixRotationY(yaw) *      // ç∂âE
		XMMatrixTranslation(
			m_position.x,
			m_position.y,
			m_position.z
		);

	Shader3D_SetWorldMatrix(world);
	ModelDraw(g_pBulletModel, world);
}


void Bullet::Kill()
{
	m_alive = false;
}

AABB Bullet::GetAABB() const
{
	const float r = 0.5f;

	AABB aabb;
	aabb.min =
	{
		m_position.x - r,
		m_position.y - r,
		m_position.z - r
	};
	aabb.max =
	{
		m_position.x + r,
		m_position.y + r,
		m_position.z + r
	};

	return aabb;
}
