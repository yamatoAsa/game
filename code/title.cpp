// É^ÉCÉgÉãêßå‰ [title.cpp]

#include "title.h"
#include "fade.h"
#include "scene.h"
#include "texture.h"
#include "sprite.h"
#include "key_logger.h"


enum TitleState
{
    TITLE_STATE_FADE_IN,
    TITLE_STATE_FIGHTER_SHOW,
};

static TitleState g_State = {};

static int g_TitleBgTexId = -1;

void Title_Initialize()
{
    g_TitleBgTexId = Texture_Load(L"resources/Title.png");
}

void Title_Finalize()
{
    //Texture_AllRelease();
}

void Title_Update(double elapsed_time)
{
    if (KeyLogger_IsTrigger(KK_ENTER))
    {
        Fade_Start(1.0, true, { 0.0,0.0,0.0 });
        Scene_Change(SCENE_GAME);
    }
}

void Title_Draw()
{
    Sprite_Draw(g_TitleBgTexId, -40.0f, -150.0f);
}
