// 軌跡エフェクトの描画　[trajectory3D.cpp]

#include "trajectory3D.h"
#include "texture.h"
#include "sprite.h"
#include "direct3d.h"
#include "shaderbillboard.h"
#include "billboard.h"
using namespace DirectX;

struct Trajectory
{
	XMFLOAT3 position;
	XMFLOAT4 color;
	float size;
	double lifeTime;
	double birthTime; // 0.0だったら未使用
};

static constexpr unsigned int TRAJECTORY_MAX = 16384;
static Trajectory g_Trajectorys[TRAJECTORY_MAX] = {};
static int g_TrajectoryTexId = -1;
static double g_Time = 0.0;

void Trajectory3D_Initialize()
{
	for (Trajectory& t : g_Trajectorys) {
		t.birthTime = 0.0;
	}

	g_Time = 0.0;

	g_TrajectoryTexId = Texture_Load(L"resources/trajectory.png");
}

void Trajectory3D_Finalize()
{
}

void Trajectory3D_Update(double elapsed_time)
{
	for (Trajectory& t : g_Trajectorys) {

		if (t.birthTime == 0.0) continue;

		double time = g_Time - t.birthTime;

		if (time > t.lifeTime) {
			t.birthTime = 0.0; // 寿命が尽きた
		}
	}

	g_Time += elapsed_time;
}

void Trajectory3D_Draw()
{
	Direct3D_SetAlphaBlendAdd();

	for (const Trajectory& t : g_Trajectorys) {

		if (t.birthTime == 0.0) continue;

		double time = g_Time - t.birthTime;
		float ratio = (float)(time / t.lifeTime);
		float size = t.size * (1.0f - ratio);
		float harf_size = size * 0.5f;
		XMFLOAT4 color = t.color;
		color.w = t.color.w * (1.0f - ratio);

		ShaderBillboard_SetColor(color);

		Billboard_Draw(g_TrajectoryTexId, t.position, { size,size },color);
	}

	Direct3D_SetAlphaBlendTransparent();
}

void Trajectory3D_Create(const DirectX::XMFLOAT3& position, const DirectX::XMFLOAT4& color, float size, double lifeTime)
{
	for (Trajectory& t : g_Trajectorys) {

		if (t.birthTime != 0.0) continue;

		t.birthTime = g_Time;
		t.lifeTime = lifeTime;
		t.color = color;
		t.position = position;
		t.size = size;
		break;
	}
}

