#pragma once
#include <DirectXMath.h>

class Barrier3D
{
public:
    void Initialize();
    void Update(double dt, bool active, bool isFPS, const DirectX::XMFLOAT3& playerPos, const DirectX::XMFLOAT3& playerfront);
    void Draw();

private:
    void DrawFPS();
    void DrawTPS();

    bool m_active = false;
    bool m_isFPS = false;

    float m_alpha = 0.0f;
    float m_drawAlpha = 0.0f;

    DirectX::XMFLOAT3 m_position{};
};
