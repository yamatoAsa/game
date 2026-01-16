//マップの管理 [Map.cpp]

#include "map.h"
using namespace DirectX;
#include "Cube.h"
#include "texture.h"
#include "mesh.h"
#include "light.h"
#include "playercamera.h"
#include "model.h"
#include "shader3D.h"


static MapObject g_MapObjects[]
{
	{ FIELD,   { 0.0f , 0.0f, 0.0f }, {{ -50.0f, -1.0f, -50.0f },{ 50.0f, 0.0f, 50.0f }} },
	{ BLOCK,   { 1.0f , 0.5f, 0.0f }}, { {} },
	{ BLOCK,   {-1.0f , 0.5f, 0.0f }}, { {} },
	{ BLOCK,   { 0.0f , 0.5f, 1.0f }}, { {} },
	{ BLOCK,   { 1.0f , 0.5f, 1.0f }}, { {} },
	{ BLOCK,   {-1.0f , 0.5f, 1.0f }}, { {} },
	{ BLOCK,   { 0.0f , 0.5f, 2.0f }}, { {} },
	{ BLOCK,   { 1.0f , 0.5f, 2.0f }}, { {} },
	{ BLOCK,   {-1.0f , 0.5f, 2.0f }}, { {} },
	{ BLOCK,   { 0.0f , 0.5f, 0.0f }}, { {} },
	{ BLOCK,   { 10.0f, 0.5f, 10.0f}}, { {} },

	{ BLOCK,   { 1.0f , 1.5f, 0.0f }}, { {} },
	{ BLOCK,   {-1.0f , 1.5f, 0.0f }}, { {} },
	{ BLOCK,   { 0.0f , 1.5f, 1.0f }}, { {} },
	{ BLOCK,   { 1.0f , 1.5f, 1.0f }}, { {} },
	{ BLOCK,   {-1.0f , 1.5f, 1.0f }}, { {} },
	{ BLOCK,   { 0.0f , 1.5f, 2.0f }}, { {} },
	{ BLOCK,   { 1.0f , 1.5f, 2.0f }}, { {} },
	{ BLOCK,   {-1.0f , 1.5f, 2.0f }}, { {} },
	{ BLOCK,   { 0.0f , 1.5f, 0.0f }}, { {} },
	{ BLOCK,   { 10.0f, 1.5f, 10.0f}}, { {} },

	{ BLOCK,   { 1.0f , 2.5f, 0.0f }}, { {} },
	{ BLOCK,   {-1.0f , 2.5f, 0.0f }}, { {} },
	{ BLOCK,   { 0.0f , 2.5f, 1.0f }}, { {} },
	{ BLOCK,   { 1.0f , 2.5f, 1.0f }}, { {} },
	{ BLOCK,   {-1.0f , 2.5f, 1.0f }}, { {} },
	{ BLOCK,   { 0.0f , 2.5f, 2.0f }}, { {} },
	{ BLOCK,   { 1.0f , 2.5f, 2.0f }}, { {} },
	{ BLOCK,   {-1.0f , 2.5f, 2.0f }}, { {} },
	{ BLOCK,   { 0.0f , 2.5f, 0.0f }}, { {} },
	{ BLOCK,   { 10.0f, 2.5f, 10.0f}}, { {} },

	{ BLOCK,   { -10.0f, 0.5f, 15.0f}}, { {} },
	{ BLOCK,   { -10.0f, 1.5f, 15.0f}}, { {} },
	{ BLOCK,   { -10.0f, 2.5f, 15.0f}}, { {} },

	{ BLOCK,   { 30.0f, 0.5f, -10.0f}}, { {} },
	{ BLOCK,   { 30.0f, 1.5f, -10.0f}}, { {} },
	{ BLOCK,   { 30.0f, 2.5f, -10.0f}}, { {} },
		
	{ BLOCK,   { 15.0f, 0.5f, -20.0f}}, { {} },
	{ BLOCK,   { 15.0f, 1.5f, -20.0f}}, { {} },
	{ BLOCK,   { 15.0f, 2.5f, -20.0f}}, { {} },
	{ BLOCK,   { 16.0f, 0.5f, -20.0f}}, { {} },
	{ BLOCK,   { 16.0f, 1.5f, -20.0f}}, { {} },
	{ BLOCK,   { 16.0f, 2.5f, -20.0f}}, { {} },

	{ BLOCK,   { -17.0f, 0.5f, 27.0f}}, { {} },
	{ BLOCK,   { -17.0f, 1.5f, 27.0f}}, { {} },
	{ BLOCK,   { -17.0f, 2.5f, 27.0f}}, { {} },
	{ BLOCK,   { -18.0f, 0.5f, 27.0f}}, { {} },
	{ BLOCK,   { -18.0f, 1.5f, 27.0f}}, { {} },
	{ BLOCK,   { -18.0f, 2.5f, 27.0f}}, { {} },

	{ BLOCK,   { -17.0f, 0.5f, -30.0f}}, { {} },
	{ BLOCK,   { -17.0f, 1.5f, -30.0f}}, { {} },
	{ BLOCK,   { -17.0f, 2.5f, -30.0f}}, { {} },
	{ BLOCK,   { -18.0f, 0.5f, -30.0f}}, { {} },
	{ BLOCK,   { -18.0f, 1.5f, -30.0f}}, { {} },
	{ BLOCK,   { -18.0f, 2.5f, -30.0f}}, { {} },

	{ BLOCK,   { 9.0f, 0.5f, 30.0f}}, { {} },
	{ BLOCK,   { 9.0f, 1.5f, 30.0f}}, { {} },
	{ BLOCK,   { 9.0f, 2.5f, 30.0f}}, { {} },
	{ BLOCK,   { 10.0f, 0.5f, 30.0f}}, { {} },
	{ BLOCK,   { 10.0f, 1.5f, 30.0f}}, { {} },
	{ BLOCK,   { 10.0f, 2.5f, 30.0f}}, { {} },
	{ BLOCK,   { 11.0f, 0.5f, 30.0f}}, { {} },
	{ BLOCK,   { 11.0f, 1.5f, 30.0f}}, { {} },
	{ BLOCK,   { 11.0f, 2.5f, 30.0f}}, { {} },
	{ BLOCK,   { 12.0f, 0.5f, 30.0f}}, { {} },
	{ BLOCK,   { 12.0f, 1.5f, 30.0f}}, { {} },
	{ BLOCK,   { 12.0f, 2.5f, 30.0f}}, { {} },
};

static int g_WoodCubeTexId { - 1 };
static int g_CubeTexId{ -1 };
static MODEL* g_pTree01{};

void Map_Initialize()
{
	g_WoodCubeTexId = Texture_Load(L"resources/wood.png");
	g_CubeTexId = Texture_Load(L"resources/Grid.png");

	g_pTree01 = ModelLoad("resources/Tree.fbx",0.1f,true);

	for (MapObject& o : g_MapObjects)
	{
		switch (o.ObjId)
		{
		break;
		case BLOCK:
		case WOODBOX:
			o.Collision = Cube_GetAABB(o.Position);
			break;
		case TREE:
			o.Collision = Model_GetAABB(g_pTree01, o.Position);
			break;
		}
	}
}

void Map_Finalize()
{
	ModelRelease(g_pTree01);
}

void Map_Draw()
{
	XMMATRIX mtxWorld;

	for (const MapObject& o : g_MapObjects)
	{
		switch (o.ObjId)
		{
		case FIELD:
			//Light_SetSpecularWorld(PlayerCamera_GetPosition(), 4.0f, { 0.3f,0.25f,0.2f,1.0f });
				MeshField_Draw();
			break;
		case BLOCK:
			//ここはライトのコード入れる
			mtxWorld = XMMatrixTranslation(o.Position.x, o.Position.y, o.Position.z);
			Cube_Draw(g_CubeTexId,mtxWorld);
			break;

		case WOODBOX:
			mtxWorld = XMMatrixTranslation(o.Position.x, o.Position.y, o.Position.z);
			Cube_Draw(g_WoodCubeTexId, mtxWorld);
			break;
		case TREE:
			mtxWorld = XMMatrixTranslation(o.Position.x, o.Position.y, o.Position.z);

			//Shader3D_SetWorldMatrix(mtxWorld);
			Shader3D_SetWorldMatrix(XMMatrixIdentity());

			ModelDraw(g_pTree01, mtxWorld);
		}
	}
}


int Map_GetObjectCount()
{
	return sizeof(g_MapObjects)/sizeof(g_MapObjects[0]);
}

const MapObject* Map_GetObject(int index)
{
	return &g_MapObjects[index];
}