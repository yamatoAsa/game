#include "damage_effect.h"
#include "texture.h"
#include "sprite.h"
#include "direct3d.h"

//--------------------------------------
void DamageEffect::Initialize()
{
    m_timer = 0.0f;
    g_WhiteTex = Texture_Load(L"resources/white.png");
}

//--------------------------------------
void DamageEffect::Trigger()
{
    if (m_timer <= 0.0f)
        m_timer = m_duration;
}

//--------------------------------------
void DamageEffect::Update(double dt)
{
    if (m_timer > 0.0f)
    {
        m_timer -= (float)dt;
        if (m_timer < 0.0f)
            m_timer = 0.0f;
    }
}

//--------------------------------------
void DamageEffect::Draw() const
{
    if (m_timer <= 0.0f)
        return;

    float alpha = m_timer / m_duration;

    float w = (float)Direct3D_GetBackBufferWidth();
    float h = (float)Direct3D_GetBackBufferHeight();

    Sprite_Draw( g_WhiteTex, 0.0f, 0.0f, w, h, false, { 1.0f, 0.3f, 0.3f, alpha } );
}

