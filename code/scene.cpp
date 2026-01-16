// 画面遷移制御 [scene.cpp]

#include "scene.h"
#include "game.h"
#include "title.h"
#include "result.h"
#include "direct3d.h"
#include "system_timer.h"
#include "gameover.h"
#include "Audio.h"

 static Scene g_Scene = SCENE_TITLE; // 今のシーン
//static Scene g_Scene = SCENE_RESULT; // debugしたいシーン
//static Scene g_Scene = SCENE_GAME;
static Scene g_SceneNext = g_Scene; // 次のシーン

void Scene_Initialize()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Initialize();
        break;
    case SCENE_GAME:
        Game_Initialize();
        break;
    case SCENE_RESULT:
        Result_Initialize();
        break;
    case SCENE_GAMEOVER:
        GameOver_Initialize();
        break;
    }
}

void Scene_Finalize()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Finalize();
        break;
    case SCENE_GAME:
        Game_Finalize();
        break;
    case SCENE_RESULT:
        Result_Finalize();
        break;
    case SCENE_GAMEOVER:
        GameOver_Finalize();
        break;
    }
}

void Scene_Update(double elapsed_time)
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Update(elapsed_time);
        break;
    case SCENE_GAME:
        Game_Update(elapsed_time);
        break;
    case SCENE_RESULT:
        Result_Update(elapsed_time);
        break;
    case SCENE_GAMEOVER:
        GameOver_Update(elapsed_time);
        break;
    }
}

void Scene_Draw()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Draw();
        break;
    case SCENE_GAME:
        Game_Draw();
        break;
    case SCENE_RESULT:
        Result_Draw();
        break;
    case SCENE_GAMEOVER:
        GameOver_Draw();
        break;
    }
}

void Scene_Refresh() // シーン更新の心臓部
{
    if (g_Scene != g_SceneNext)
    {
        StopAllBGM();
        // 現在のシーンの後片付け
        Scene_Finalize();

        g_Scene = g_SceneNext;

        // 次のシーンの初期化
        Scene_Initialize();
        SystemTimer_Reset();
    }
}

void Scene_Change(Scene scene)
{
    g_SceneNext = scene;
}
