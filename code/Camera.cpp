#include "Camera.h"
#include "map.h"
#include "collision.h"
#include "direct3d.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "key_logger.h"
#include "mouse.h"
#include "debug_text.h"
#include <sstream>


const DirectX::XMFLOAT3 CalcForward(float yaw, float pitch)
{
	return
	{
		sinf(yaw) * cosf(pitch),
		sinf(pitch),
		cosf(yaw) * cosf(pitch)
	};
}

float Clamp(float v, float minV, float maxV)
{
	if (v < minV) return minV;
	if (v > maxV) return maxV;
	return v;
}

void PlayerCamera::Initialize()
{
	m_position = { 0.0f, 3.0f, -8.0f };
	m_front = { 0.0f, 0.0f, 1.0f };
	m_fov = XMConvertToRadians(60.0f);
}

void PlayerCamera::Update(double dt, const XMFLOAT3& playerPos, const XMFLOAT3& playerFront, float yaw, float pitch, bool isAiming)
{
	// エイムしたらFPS視点
	if (isAiming)
	{
		UpdateFPS(playerPos, yaw,pitch);
		m_fov = XMConvertToRadians(50.0f);
	}
	else
	{
		UpdateTPS(playerPos,yaw,pitch);
		m_fov = XMConvertToRadians(60.0f);
	}

	// View
	XMMATRIX view = XMMatrixLookAtLH(XMLoadFloat3(&m_position), XMLoadFloat3(&m_position) + XMLoadFloat3(&m_front), { 0.0f,1.0f,0.0f });

	XMStoreFloat4x4(&m_view, view);

	// Projection
	float aspect = (float)Direct3D_GetBackBufferWidth() / (float)Direct3D_GetBackBufferHeight();

	XMMATRIX proj = XMMatrixPerspectiveFovLH(m_fov, aspect, 0.1f, 200.0f);

	XMStoreFloat4x4(&m_proj, proj);
}

void PlayerCamera::UpdateTPS(const XMFLOAT3& playerPos, float yaw, float pitch)
{
	const float distance = 8.0f;
	const float baseHeight = 2.5f;
	const float shoulder = 0.0f;

	pitch = Clamp(
		pitch,
		XMConvertToRadians(-80.0f),
		XMConvertToRadians(80.0f)
	);

	float cosP = cosf(pitch);
	float sinP = sinf(pitch);

	XMFLOAT3 offset =
	{
		sinf(yaw) * cosP * distance,
		sinP * distance,
		cosf(yaw) * cosP * distance
	};

	XMFLOAT3 right =
	{
		cosf(yaw),
		0.0f,
	   -sinf(yaw)
	};

	XMFLOAT3 desiredPos =
	{
		playerPos.x - offset.x + right.x * shoulder,
		playerPos.y + baseHeight - offset.y,
		playerPos.z - offset.z + right.z * shoulder
	};

	XMFLOAT3 rayStart =
	{
		playerPos.x,
		playerPos.y + baseHeight,
		playerPos.z
	};

	float bestRate = 1.0f;

	for (int i = 0; i < Map_GetObjectCount(); ++i)
	{
		float rate;
		if (Collision_IsHitSegmentAABB_Rate(
			rayStart,
			desiredPos,
			Map_GetObject(i)->Collision,
			rate))
		{
			bestRate = std::min(bestRate, rate);
		}
	}

	// 壁めり込み防止
	bestRate = std::max(0.0f, bestRate - 0.05f);

	XMFLOAT3 finalPos =
	{
		rayStart.x + (desiredPos.x - rayStart.x) * bestRate,
		rayStart.y + (desiredPos.y - rayStart.y) * bestRate,
		rayStart.z + (desiredPos.z - rayStart.z) * bestRate
	};

	m_position = finalPos;

	XMFLOAT3 viewDir =
	{
		sinf(yaw) * cosf(pitch),
		sinf(pitch),
		cosf(yaw) * cosf(pitch)
	};

	XMVECTOR f = XMVector3Normalize(XMLoadFloat3(&viewDir));
	XMStoreFloat3(&m_front, f);

	XMVECTOR start = XMLoadFloat3(&rayStart);
	XMVECTOR end = XMLoadFloat3(&desiredPos);

	XMVECTOR camPos = start + (end - start) * bestRate;
	XMStoreFloat3(&m_position, camPos);

	// プレイヤーを見る
	XMFLOAT3 target =
	{
		playerPos.x + viewDir.x * 10.0f,
		playerPos.y + baseHeight + viewDir.y * 10.0f,
		playerPos.z + viewDir.z * 10.0f
	};

	XMVECTOR look =
		XMLoadFloat3(&target) - XMLoadFloat3(&m_position);

	XMStoreFloat3(&m_front, XMVector3Normalize(look));
}




void PlayerCamera::UpdateFPS( const XMFLOAT3& playerPos, float yaw, float pitch)
{
	// 目線の位置
	m_position =
	{
		playerPos.x,
		playerPos.y + 1.0f,
		playerPos.z
	};

	// 前方向
	XMFLOAT3 front = CalcForward(yaw, pitch);

	XMVECTOR f = XMVector3Normalize(XMLoadFloat3(&front));
	XMStoreFloat3(&m_front, f);
}

const XMFLOAT4X4& PlayerCamera::GetWorldMatrix() const
{
	return m_world;
}

const XMFLOAT4X4& PlayerCamera::GetViewMatrix() const
{
	return m_view;
}

const XMFLOAT4X4& PlayerCamera::GetProjectionMatrix() const
{
	return m_proj;
}

const XMFLOAT3& PlayerCamera::GetPosition() const
{
	return m_position;
}

const XMFLOAT3& PlayerCamera::GetFront() const
{
	return m_front;
}

const float PlayerCamera::GetYaw() const
{
	return m_yaw;
}

const float PlayerCamera::GetPitch() const
{
	return m_pitch;
}
