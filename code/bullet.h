//íeä€ÇÃèàóù[bullet.h]

#ifndef BULLET_H
#define BULLET_H

#include <DirectXMath.h>
#include "collision.h"

// Bullet
class Bullet
{
public:
    void Initialize(const DirectX::XMFLOAT3& pos,const DirectX::XMFLOAT3& dir);

    void Update(double dt);
    void Draw();

    bool IsAlive() const { return m_alive; }
    void Kill();

    AABB GetAABB() const;

    const DirectX::XMFLOAT3& GetPosition() const { return m_position; }
    const DirectX::XMFLOAT3& GetPrevPosition() const { return m_prevPosition; }
    const DirectX::XMFLOAT3& GetDirection() const { return m_dir; }
private:
    DirectX::XMFLOAT3 m_position{};
    DirectX::XMFLOAT3 m_prevPosition;
    DirectX::XMFLOAT3 m_velocity{};
    DirectX::XMFLOAT3 m_dir{};   // íeÇÃêiçsï˚å¸


    float m_life = 0.0f;
    bool m_alive = true;
};

extern Bullet g_Bullet;

#endif //BULLET_H
