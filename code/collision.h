// コリジョン判定 [collision.h]

#ifndef COLLISION_H
#define COLLISION_H

#include <d3d11.h>
#include <DirectXMath.h>

struct Sphere
{
    DirectX::XMFLOAT3 center; // 中心座標
    float radius; // 半径
};

struct Circle // 丸の定義
{
    DirectX::XMFLOAT2 center; // 中心座標
    float radius; // 半径
};

struct Box // 四角の定義
{
    DirectX::XMFLOAT2 center;
    float half_width;
    float half_height;
};

struct AABB
{
    DirectX::XMFLOAT3 min;
    DirectX::XMFLOAT3 max;

    DirectX::XMFLOAT3 GetCenter() const
    {
        DirectX::XMFLOAT3 center;
        center.x = min.x + (max.x - min.x) * 0.5f;
        center.y = min.y + (max.y - min.y) * 0.5f;
        center.z = min.z + (max.z - min.z) * 0.5f;
        return center;
    }
    DirectX::XMFLOAT3 GetHalf() const {
        DirectX::XMFLOAT3 half;
        half.x = (max.x - min.x) * 0.5f;
        half.y = (max.y - min.y) * 0.5f;
        half.z = (max.z - min.z) * 0.5f;
        return half;
    }
};

struct Hit
{
    bool isHit;
    DirectX::XMFLOAT3 normal;
};

bool Collision_IsOverlapSphere(const Sphere& a, const Sphere& b);
bool Collision_IsOverlapSphere(const Sphere& a, const DirectX::XMFLOAT3& point);
bool Collision_OverlapCircle(const Circle& a, const Circle& b);
bool Collision_OverlapBox(const Box& a, const Box& b);
bool Collision_IsOverlapAABB(const AABB& a, const AABB& b);

bool Collision_IsHitSegmentAABB(const DirectX::XMFLOAT3& start,const DirectX::XMFLOAT3& end,const AABB& box);
bool Collision_IsHitSegmentAABB_Rate( const DirectX::XMFLOAT3& start, const DirectX::XMFLOAT3& end, const AABB& box, float& outRate);


// aのどの面にbが衝突したか？
Hit Collision_IsHitAABB(const AABB& a, const AABB& b);

void Collision_DebugInitialize(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
void Collision_DebugFinalize(); // 頂点バッファー回収
void Collision_DebugDraw(const Circle& circle, const DirectX::XMFLOAT4& color = { 1.0f, 1.0f, 1.0f, 1.0f });
void Collision_DebugDraw(const Box& box, const DirectX::XMFLOAT4& color = { 1.0f, 1.0f, 1.0f, 1.0f });
void Collision_DebugDrawLine3D(const DirectX::XMFLOAT2& a, const DirectX::XMFLOAT2& b, const DirectX::XMFLOAT4& color);


#endif // COLLISION_H

