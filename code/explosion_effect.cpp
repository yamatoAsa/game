// explosion_effect.cpp
#include "explosion_effect.h"
#include "texture.h"
#include "sprite_anim.h"
#include "billboard.h"

static int g_TexId = -1;
static int g_AnimPatternId = -1;
static int g_AnimPlayId = -1;
static DirectX::XMFLOAT3 g_Pos{};
static bool g_Playing = false;

void ExplosionEffect_Initialize()
{
    g_TexId = Texture_Load(L"resources/Explosion2.png");
    g_AnimPatternId = SpriteAnim_RegisterPattern(
        g_TexId, 16, 4, 0.1, { 256,256 }, { 0,0 }, false
    );
}

void ExplosionEffect_Play(const DirectX::XMFLOAT3& pos)
{
    if (g_Playing) return;

    g_Pos = pos;
    g_AnimPlayId = SpriteAnim_CreatePlayer(g_AnimPatternId);
    g_Playing = true;
}

void ExplosionEffect_Update()
{
    if (!g_Playing) return;

    if (SpriteAnim_IsStopped(g_AnimPlayId))
    {
        SpriteAnim_DestroyPlayer(g_AnimPlayId);
        g_AnimPlayId = -1;
        g_Playing = false;
    }
}

void ExplosionEffect_Draw()
{
    if (!g_Playing) return;

    BillboardAnim_Draw(g_AnimPlayId, g_Pos, { 4.0f, 4.0f });
}
