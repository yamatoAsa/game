#include "hpbar.h"
#include "sprite.h"
#include "texture.h"

static int g_WhiteTex = -1;

void HPBar::Initialize()
{
    g_WhiteTex = Texture_Load(L"resources/white.png");
}

void HPBar::Draw(int hp, int maxHp) const
{
    if (maxHp <= 0) return;

    const float x = 500.0f;
    const float y = 800.0f;

    const float width = 600.0f;
    const float height = 40.0f;

    float ratio = (float)hp / (float)maxHp;
    if (ratio < 0.0f) ratio = 0.0f;

    // ”wŒii•j
    Sprite_Draw(g_WhiteTex,
        x, y,
        width, height,
        false,
        { 0.0f, 0.0f, 0.0f, 0.8f }
    );

    // HP–{‘Ì
    Sprite_Draw(g_WhiteTex,
        x, y,
        width * ratio, height,
        false,
        { 0.0f, 0.5f, 0.7f, 0.9f }
    );
}
