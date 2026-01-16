#include "boss_hpbar.h"
#include "sprite.h"
#include "texture.h"

static int m_frameTex = -1;
static int m_frameTex1 = -1;
static int m_barTex = -1;

void BossHPBar::Initialize()
{
    m_frameTex = Texture_Load(L"resources/frame.png");
    m_frameTex1 = Texture_Load(L"resources/frame1.png");
    m_barTex = Texture_Load(L"resources/white.png");
}

void BossHPBar::Update(double dt, int hp, int maxHp)
{
    if (!m_visible) return;

    if (maxHp <= 0)
    {
        m_hpRate = 1.0f;
        m_damageRate = 1.0f;
        return;
    }

    float target = (float)hp / (float)maxHp;
    // 現在HPは即反映
    m_hpRate = target;

    // 遅れバーはゆっくり追従
    const float SPEED = 0.02f;
    if (m_damageRate > m_hpRate)
    {
        m_damageRate -= SPEED * (float)dt;
        if (m_damageRate < m_hpRate)
            m_damageRate = m_hpRate;
    }
}

void BossHPBar::Draw()
{
    if (!m_visible) return;

    float x = 400.0f;
    float y = 20.0f;

    // フレーム
    Sprite_Draw(m_frameTex, 0,-450);
    
    // 遅れバー（暗赤）
    Sprite_Draw(
        m_barTex,
        x ,
        y ,
        m_width * m_damageRate,
        m_height,
        false,
        { 0.5f, 0.1f, 0.1f, 1.0f }
    );

    // 現在HP（明るい赤）
    Sprite_Draw(
        m_barTex,
        x ,
        y ,
        m_width * m_hpRate,
        m_height,
        false,
        { 0.9f, 0.2f, 0.2f, 0.6f }
    );

    Sprite_Draw(m_frameTex1, 0, -420);

}

void BossHPBar::Show(bool enable)
{
    // すでに同じ状態なら何もしない
    if (m_visible == enable)
        return;

    m_visible = enable;

    if (enable)
    {
        // 表示開始時
        m_hpRate = 1.0f;
        m_damageRate = 1.0f;
    }
    else
    {
        m_hpRate = 1.0f;
        m_damageRate = 1.0f;
    }
}

