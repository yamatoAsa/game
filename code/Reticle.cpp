#include "reticle.h"
#include "texture.h"
#include "sprite.h"
#include "direct3d.h"

void Reticle::Initialize()
{
    m_textureId = Texture_Load(L"resources/Reticle.png");
}

void Reticle::Draw() const
{
    const float screenW = (float)Direct3D_GetBackBufferWidth();
    const float screenH = (float)Direct3D_GetBackBufferHeight();

    Sprite_Draw(m_textureId, screenW * 0.46f, screenH * 0.43f, 128, 128);
}

