//É}ÉbÉvÇÃä«óù [map.h]

#ifndef MAP_H
#define MAP_H

#include <DirectXMath.h>
#include "collision.h"

void Map_Initialize();
void Map_Finalize();

//void Map_Update(double elapsed_time);
void Map_Draw();

int Map_GetObjectCount();

enum ObjectKind
{
	FIELD,
	BLOCK,
	WOODBOX,
	TREE
};

struct MapObject
{
	int ObjId;
	DirectX::XMFLOAT3 Position;
	AABB Collision; // Aabb
};

const MapObject* Map_GetObject(int index);

#endif MAP_H
