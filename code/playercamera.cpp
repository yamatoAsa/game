//プレイヤーカメラ制御[playercamera.cpp]

#include "playercamera.h"
#include "direct3d.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "player.h"

/*
static XMFLOAT3 g_CameraFront{ 0.0,0.0,1.0 };    //前方向ベクトル
static  XMFLOAT3 g_CameraPosition{ 0.0,0.0,0.0 };
static XMFLOAT4X4 g_CameraMatrix{};
static XMFLOAT4X4 g_CameraPerspectiveMatrix{};

//static XMFLOAT4X4 g_PerspectiveMatrix;

void PlayerCamera_Initialize()
{

}

void PlayerCamera_Finalize()
{

}

void PlayerCamera_Update(double elapsed_time)
{
	//XMVECTOR position = XMLoadFloat3(&Player_GetPosition()) - XMLoadFloat3(&Player_GetFront()) * 5.0f;
	XMVECTOR position = XMLoadFloat3(&Player_GetPosition());
	position *= {1.0f, 0.0f, 1.0f};

	XMVECTOR target = position;

	position += {0.0f, 4.0f, -10.0f};

	XMVECTOR front = XMVector3Normalize(target - position);
	XMStoreFloat3(&g_CameraPosition, position);
	XMStoreFloat3(&g_CameraFront, front);

	//ビュー座標変換行列の作成
	XMMATRIX mtxView = XMMatrixLookAtLH(position, target,{ 0.0f,1.0f,0.0f }); // 上方向

	//カメラ行列を保存
	XMStoreFloat4x4(&g_CameraMatrix,mtxView);

	//パースペクティブ行列の作成
	//constexpr float fovangleY = XMConvertToRadians(60.0f); //XMConvertToRadians ラジアン角に直してくれるマクロ
	float aspectRatio = (float)Direct3D_GetBackBufferWidth() / Direct3D_GetBackBufferHeight();
	float nearz = float(0.1);
	float farz = 200.0;

	XMMATRIX mtxPerspective = XMMatrixPerspectiveFovLH(1.0f, aspectRatio, nearz, farz); //バックバッファ取得関数はint型だからキャストして計算　整数同士の計算は小数点以下四捨五入される

	// パースペクティブ行列の保存
	//XMStoreFloat4x4(&g_CameraMatrix, mtxView);
	XMStoreFloat4x4(&g_CameraPerspectiveMatrix, mtxPerspective);
}

/*
const DirectX::XMFLOAT4X4& PlayerCamera_GetMatrix()
{
	return g_CameraMatrix;
}

const DirectX::XMFLOAT4X4& PlayerCamera_GetPerspectiveMatrix()
{
	return g_PerspectiveMatrix;
}
*/

/*
const DirectX::XMFLOAT3& PlayerCamera_GetFront()
{
	return g_CameraFront;
}

const DirectX::XMFLOAT4X4& PlayerCamera_GetViewMatrix()
{
	return g_CameraMatrix;
}

const DirectX::XMFLOAT4X4& PlayerCamera_GetPerspectiveMatrix()
{
	return g_CameraPerspectiveMatrix;
}

const DirectX::XMFLOAT3& PlayerCamera_GetPosition()
{
	return g_CameraPosition;
}
*/

