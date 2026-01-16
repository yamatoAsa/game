#include "result.h"
#include "scene.h"
#include "sprite.h"
#include "texture.h"
#include "key_logger.h"
#include "fade.h"

static int g_ResultBgTexId = -1;

void Result_Initialize()
{
    g_ResultBgTexId = Texture_Load(L"resources/Result.png");
}

void Result_Finalize()
{
}

void Result_Update(double elapsed_time)
{
    if (KeyLogger_IsTrigger(KK_T))
    {
        Fade_Start(1.0, true); // Fade OUT
    }

    if (Fade_GetState() == FADE_STATE_FINISHED_OUT)
    {
        Scene_Change(SCENE_TITLE);
    }
}

void Result_Draw()
{
    Sprite_Draw(g_ResultBgTexId, -20.0f, -150.0f);
}
