#ifndef CAMERA_H
#define CAMERA_H

#include <DirectXMath.h>

class PlayerCamera
{
public:
    void Initialize();
    void Update(
        double elapsed_time,
        const DirectX::XMFLOAT3& playerPos,
        const DirectX::XMFLOAT3& playerFront,
        float yaw, float pitch,
        bool isAiming
    );

    // 行列取得
    const DirectX::XMFLOAT4X4& GetWorldMatrix() const;
    const DirectX::XMFLOAT4X4& GetViewMatrix() const;
    const DirectX::XMFLOAT4X4& GetProjectionMatrix() const;

    // カメラ情報
    const DirectX::XMFLOAT3& GetPosition() const;
    const DirectX::XMFLOAT3& GetFront() const;
    const float GetYaw() const;
    const float GetPitch() const;

private:
    void UpdateTPS(const DirectX::XMFLOAT3& playerPos, float yaw, float pitch);
    void UpdateFPS(const DirectX::XMFLOAT3& playerPos, float yaw, float pitch);

    // Transform
    DirectX::XMFLOAT3 m_position{};
    DirectX::XMFLOAT3 m_front{ 0.0f,0.0f,1.0f };

    // Matrix
    DirectX::XMFLOAT4X4 m_world{};
    DirectX::XMFLOAT4X4 m_view{};
    DirectX::XMFLOAT4X4 m_proj{};

    // Camera param
    float m_fov{};
    float m_yaw = 0.0f;
    float m_pitch = 0.0f;
    float m_distance = 0.0f;   // プレイヤーからの距離
    float m_height = 0.0f;   // 高さ
    float m_shoulder = 0.0f;   // 右肩オフセット
};

const DirectX::XMFLOAT3 CalcForward(float yaw, float pitch);

float Clamp(float v, float minV, float maxV);

extern PlayerCamera g_PlayerCamera;

#endif //CAMERA_H
