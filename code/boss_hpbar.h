#pragma once
#include <DirectXMath.h>

class BossHPBar
{
public:
    void Initialize();
    void Update(double dt, int currentHP, int maxHP);
    void Draw();

    void Show(bool enable);

private:
    bool  m_visible = false;

    float m_hpRate = 1.0f;        // åªç›HP
    float m_damageRate = 1.0f;    // íxÇÍÉoÅ[óp

    float m_width = 740.0f;
    float m_height = 80.0f;

    int m_frameTex = -1;
    int m_barTex = -1;
};
