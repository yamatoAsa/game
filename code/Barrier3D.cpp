#include "barrier3d.h"
#include "billboard.h"
#include "texture.h"
#include "direct3d.h"
#include <algorithm>
#include "Camera.h"
using namespace DirectX;

static int g_BarrierTex = -1;

void Barrier3D::Initialize()
{
    g_BarrierTex = Texture_Load(L"resources/barrier.png");
}

void Barrier3D::Update(
    double dt,
    bool active,
    bool isFPS,
    const XMFLOAT3& playerPos,
    const XMFLOAT3& playerFront
)
{
    using namespace DirectX;

    m_active = active;
    m_isFPS = isFPS;

    XMFLOAT3 basePos{};
    XMFLOAT3 dir{};

    if (m_isFPS)
    {
        // FPS：カメラ基準（視点に完全追従）
        basePos = g_PlayerCamera.GetPosition();
        dir = g_PlayerCamera.GetFront();
    }
    else
    {
        // TPS：プレイヤー基準
        basePos = playerPos;
        basePos.y += 1.0f;
        dir = playerFront;
    }

    XMVECTOR f = XMVector3Normalize(XMLoadFloat3(&dir));
    XMFLOAT3 fn{};
    XMStoreFloat3(&fn, f);

    const float dist = isFPS ? 0.8f : 1.6f;

    m_position =
    {
        basePos.x + fn.x * dist,
        basePos.y + fn.y * dist,
        basePos.z + fn.z * dist
    };

    // フェード制御
    const float SPEED = 6.0f;
    if (m_active) m_alpha = std::min(1.0f, m_alpha + SPEED * (float)dt);
    else          m_alpha = std::max(0.0f, m_alpha - SPEED * (float)dt);

    // FPS時は少し透明
    m_drawAlpha = isFPS ? m_alpha * 0.4f : m_alpha;
}



void Barrier3D::Draw()
{
    if (m_drawAlpha <= 0.01f) return;

    if (m_isFPS)
    {
        DrawFPS();
    }
    else
    {
        DrawTPS();
    }
}

void Barrier3D::DrawFPS()
{
    /*
    XMFLOAT3 camPos = g_PlayerCamera.GetPosition();
    XMFLOAT3 camFront = g_PlayerCamera.GetFront();

    XMFLOAT3 pos =
    {
        camPos.x + camFront.x * 0.8f,
        camPos.y + camFront.y * 0.8f,
        camPos.z + camFront.z * 0.8f,
    };

    Billboard_Draw(
        g_BarrierTex,
        pos,
        { 1.6f, 1.6f },
        { 0.2f, 0.8f, 1.0f, m_drawAlpha },
        { 0.5f, 0.5f }
    );
    */

    Billboard_Draw(
        g_BarrierTex,
        m_position,
        { 1.8f, 1.8f },
        { 0.2f, 0.8f, 1.0f, m_drawAlpha },
        { 0.5f, 0.5f }
    );
}

void Barrier3D::DrawTPS()
{
    Billboard_Draw(
        g_BarrierTex,
        m_position,
        { 2.0f, 2.0f },
        { 0.2f, 0.8f, 1.0f, m_drawAlpha },
        { 0.5f, 0.5f }
    );
}


