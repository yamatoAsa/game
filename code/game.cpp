// ゲーム本体[game.cpp]

#include "game.h"
#include "Cube.h"
#include "mesh.h"
#include "shader3D.h"
#include "grid.h"
#include "Camera.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "key_logger.h"
#include "sampler.h"
#include "light.h"
#include "model.h"
#include "player.h"
#include "collision.h"
#include "map.h"
#include "bullet.h"
#include "bullet_manager.h"
#include "billboard.h"
#include "texture.h"
#include "sprite_anim.h"
#include "bullet_hit_effect.h"
#include "trajectory3D.h"
#include "shader3D_unlit.h"
#include "enemy.h"
#include "mouse.h"
#include "direct3d.h"
#include "sprite.h"
#include "light_camera.h"
#include "circle_shadow.h"
#include "reticle.h"
#include "damage_effect.h"
#include "hpbar.h"
#include "weapon.h"
#include "skybox.h"
#include "skybox_shader.h"
#include "scene.h"
#include "fade.h"
#include "system_timer.h"
#include "boss_hpbar.h"
#include "Audio.h"
#include "explosion_effect.h"


Player g_Player;

PlayerCamera g_PlayerCamera;

Enemy g_Enemy;

static Reticle g_Reticle;

static HPBar g_HPBar;

DamageEffect g_DamageEffect;

static BossHPBar g_BossHPBar;

static constexpr int NUM_VERTEX = 3 * 2 * 6; // 頂点数


static float g_x = 0.0f;
static float g_angle = 1.0f;
static float g_scale = 1.0;
static double g_AccumulatedTime = 0.0;
static float s_resultDelay = 0.0f;
static XMFLOAT3 g_CubePosition{}; //後で消す
static XMFLOAT3 g_CubeVelocity{};

static MODEL* g_pModelTest = nullptr;

static int g_AnimPatternId = -1;

static bool g_IsDebug = false;

// 注意！初期化で外部から設定されるもの。Release不要。
static ID3D11Device* g_pDevice = nullptr;
static ID3D11DeviceContext* g_pContext = nullptr;

static enum class BGMState
{
	Default,
	Alert,
	Battle
};

static BGMState g_CurrentBGM = BGMState::Default;

// SE
int g_SE_SHOT = -1;
int g_SE_SHOT2 = -1;
int g_SE_GUARD = -1;
int g_SE_HIT = -1;
int g_SE_EXPLOSION = -1;
// BGM
int g_BGM_Default = -1;
int g_BGM_Alert = -1;
int g_BGM_Battle = -1;

void Game_Initialize()
{
	s_resultDelay = 0.0f;
	InitAudio();

	g_BGM_Default = LoadAudio("resources/bgm_default.wav");
	g_BGM_Alert = LoadAudio("resources/bgm_alert.wav");
	g_BGM_Battle = LoadAudio("resources/bgm_battle.wav");

	g_SE_SHOT = LoadAudio("resources/se_shot.wav");
	g_SE_SHOT2 = LoadAudio("resources/se_shot2.wav");
	g_SE_GUARD = LoadAudio("resources/se_guard.wav");
	g_SE_HIT = LoadAudio("resources/se_hit.wav");
	g_SE_EXPLOSION = LoadAudio("resources/se_explosion.wav");

	PlayAudio(g_BGM_Default, true);

	MeshField_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	Cube_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	g_Reticle.Initialize();
	g_DamageEffect.Initialize();
	g_HPBar.Initialize();
	g_BossHPBar.Initialize();
	g_Player.Initialize({ 0.0f, 1.0f, -5.0f });
	BulletManager_Initialize();
	ExplosionEffect_Initialize();
	g_PlayerCamera.Initialize();
	g_Enemy.Initialize({ 0.0f,0.0f,10.0f });
	Map_Initialize();
	Shader3DUnlit_Initialize();
	SkyboxShader_Initialize(Direct3D_GetDevice(),Direct3D_GetContext());
	SkyBox_Initialize();
	// Cubemap 読み込み
	const wchar_t* files[6] =
	{
		L"resources/space.png",    // 正面から見て右
		L"resources/space.png",      // 左
		L"resources/sun.png",      // 上
		L"resources/space.png",    // 下
		L"resources/space1.png",  // 前
		L"resources/space2.png",  // 後ろ
	};
	ID3D11ShaderResourceView* skyCubemapSRV =
		Texture_LoadCubemap(files);

	// SkyBoxをセット
	SkyBox_SetCubemap(skyCubemapSRV);

	Billboard_Initialize();
	BulletHitEffect_Initialize();
	Trajectory3D_Initialize();
	LightCamera_Initialize({ -1.0f,-1.0f,1.0f }, { 20.0f,20.0f,-20.0f });
	CircleShadow_Initialize();


	g_IsDebug = false;
	Fade_Start(4.0, false, { 0.0,0.0,0.0 });
}
	

void Game_Finalize()
{
	MeshField_Finalize();
	Cube_Finalize();
	BulletHitEffect_Finalize();
	Map_Finalize();
	Shader3DUnlit_Finalize();
	SkyBox_Finalize();
	SkyboxShader_Finalize();
	Billboard_Finalize();
	Trajectory3D_Finalize();
	LightCamera_Finalize();
	CircleShadow_Finalize();
}

void Game_Update(double elapsed_time)
{
    g_AccumulatedTime += elapsed_time;

	BulletManager_Update(elapsed_time, g_Player, g_Enemy);
	g_Player.Update(elapsed_time);
	g_Weapon.Update(elapsed_time);
	g_PlayerCamera.Update(
		elapsed_time,
		g_Player.GetPosition(),
		g_Player.GetFront(),
		g_Player.GetYaw(),
		g_Player.GetPitch(),
		g_Player.IsAiming()
	);
	g_Player.UpdateBarrier(elapsed_time);
	g_Enemy.Update(elapsed_time, g_Player);

	if (g_Enemy.IsDead())
	{
		s_resultDelay += (float)elapsed_time;
		if (s_resultDelay > 3.8f)
		{
			Scene_Change(SCENE_RESULT);
			return;
		}
	}
	else
	{
		s_resultDelay = 0.0f; // 生きてる間は常にリセット
	}


	if (!g_Enemy.IsDead())
	{
		g_BossHPBar.Show(true);
		g_BossHPBar.Update(elapsed_time, g_Enemy.GetHP(), g_Enemy.GetMaxHP());
	}
	else
	{
		g_BossHPBar.Show(false);
	}

    g_x = (float)sin((float)g_AccumulatedTime) * (float)4.5;
    g_angle = (float)g_AccumulatedTime * (float)1.0;
    g_scale = ((float)sin((float)g_AccumulatedTime) + (float)1.0) * (float)0.5 * (float)5.0;

	XMVECTOR cube_position = XMLoadFloat3(&g_CubePosition);
	cube_position += XMLoadFloat3(&g_CubeVelocity) * (float)elapsed_time;
	XMStoreFloat3(&g_CubePosition, cube_position);

	Trajectory3D_Update(elapsed_time);

	BulletHitEffect_Update();

	g_DamageEffect.Update(elapsed_time);

	ExplosionEffect_Update();

	// PlayerとEnemyの衝突判定
	if (!g_Enemy.IsDead())
	{
		AABB playerAABB = g_Player.GetAABB();
		AABB enemyAABB = g_Enemy.GetAABB();

		Hit hit = Collision_IsHitAABB(enemyAABB, playerAABB);
		if (hit.isHit)
		{
			XMFLOAT3 n = hit.normal;
			n.y = 0.0f;

			float len = sqrtf(n.x * n.x + n.z * n.z);
			if (len > 0.0001f)
			{
				n.x /= len;
				n.z /= len;

				const float P_PUSH_BACK = 0.01f;
				const float E_PUSH_BACK = 0.05f;

				XMFLOAT3 p = g_Player.GetPosition();
				XMFLOAT3 e = g_Enemy.GetPosition();

				p.x += n.x * P_PUSH_BACK;
				p.z += n.z * P_PUSH_BACK;

				e.x -= n.x * E_PUSH_BACK;
				e.z -= n.z * E_PUSH_BACK;

				g_Player.SetPosition(p);
				g_Enemy.SetPosition(e);
			}
		}
		if (g_Player.IsDead())
		{
			Scene_Change(SCENE_GAMEOVER);
		}
	}

	// BGM制御
	BGMState next = BGMState::Default;

	EnemyState es = g_Enemy.GetState();

	if (es == EnemyState::Chase || es == EnemyState::Attack || es == EnemyState::Ranged)
	{
		next = BGMState::Battle;
	}
	else if (es == EnemyState::Alert)
	{
		next = BGMState::Alert;
	}

	if (next != g_CurrentBGM)
	{
		// 停止
		StopAudio(g_BGM_Default);
		StopAudio(g_BGM_Alert);
		StopAudio(g_BGM_Battle);

		// 再生
		switch (next)
		{
		case BGMState::Default:
			PlayAudio(g_BGM_Default, true);
			break;
		case BGMState::Alert:
			PlayAudio(g_BGM_Alert, true);
			break;
		case BGMState::Battle:
			PlayAudio(g_BGM_Battle, true);
			break;
		}

		g_CurrentBGM = next;
	}
}

void Game_Draw()
{
	Direct3D_SetBackBuffer();
	Direct3D_ClearBackBuffer();

	XMFLOAT4X4 skyview = g_PlayerCamera.GetViewMatrix();
	// 平行移動を消す
	skyview._41 = 0.0f;
	skyview._42 = 0.0f;
	skyview._43 = 0.0f;
	SkyBox_Draw(skyview, g_PlayerCamera.GetProjectionMatrix());
	Direct3D_SetDepthEnable(true);

	Mouse_State ms{};
	Mouse_GetState(&ms);

	Direct3D_SetLightViewProjectionMatrix(XMMATRIX(LightCamera_GetViewMatrix()) * XMMATRIX(LightCamera_GetProjectionMatrix()));

	// ビルボードにカメラの行列を設定する
	Billboard_SetViewMatrix(g_PlayerCamera.GetViewMatrix());

	// カメラに関する行列をシェーダーに設定する
	Shader3D_SetWorldMatrix(XMLoadFloat4x4(&g_PlayerCamera.GetWorldMatrix()));

	Shader3D_SetViewMatrix(XMLoadFloat4x4(&g_PlayerCamera.GetViewMatrix()));

	Shader3D_SetProjectionMatrix(XMLoadFloat4x4(&g_PlayerCamera.GetProjectionMatrix()));

	Shader3D_SetLightViewProjMatrix(XMMATRIX(LightCamera_GetViewMatrix()) * XMMATRIX(LightCamera_GetProjectionMatrix()));	

	// テクスチャーサンプラーの設定
	Sampler_SetFilterAnisotropic();

	
	// 各種ライトの設定
	Light_SetAmbient({ 0.3f,0.3f,0.3f });
	
	XMVECTOR v{ -1.0f,-1.0f,1.0f };
	v = XMVector3Normalize(v);
	
	XMFLOAT4 dir;
	XMStoreFloat4(&dir, v);
		

	Light_SetDirectionalWorld(dir, { 1.0f,0.9f,0.7f,1.0f });
	//1.0f, 0.9f, 0.7f, 1.0f


	Light_SetSpecularWorld(g_PlayerCamera.GetPosition(), 50.0f, { 0.3f,0.3f,0.3f,0.3f });

	Map_Draw();

	g_Player.Draw();

	g_Enemy.Draw();

	ExplosionEffect_Draw();

	BulletManager_Draw();

	Trajectory3D_Draw();

	BulletHitEffect_Draw();

	g_DamageEffect.Draw();
	Direct3D_SetDepthEnable(false);
	if (g_Player.IsAiming())
	{
		g_Reticle.Draw();
	}
	g_HPBar.Draw(g_Player.GetHP(), g_Player.GetMaxHP());
	g_BossHPBar.Draw();
	Direct3D_SetDepthEnable(true);
}
