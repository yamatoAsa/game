#include "gameover.h"
#include "scene.h"
#include "sprite.h"
#include "texture.h"
#include "key_logger.h"
#include "fade.h"

static int g_GameOverBgTexId = -1;

void GameOver_Initialize()
{
    g_GameOverBgTexId = Texture_Load(L"Resources/GameOver.png");
}

void GameOver_Finalize()
{
}

void GameOver_Update(double elapsed_time)
{
    if (KeyLogger_IsTrigger(KK_R))
    {
        Fade_Start(1.0, true); // Fade OUT
    }

    if (Fade_GetState() == FADE_STATE_FINISHED_OUT)
    {
        Scene_Change(SCENE_GAME);
    }
}

void GameOver_Draw()
{
    Sprite_Draw(g_GameOverBgTexId, -100.0f, 0.0f);
}