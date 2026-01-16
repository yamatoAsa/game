#include "light_camera.h"
using namespace DirectX;

static XMFLOAT3 g_Position{};
static XMFLOAT3 g_Front{ 0.0f,1.0f,0.0f };

void LightCamera_Initialize(const DirectX::XMFLOAT3& world_directional, const DirectX::XMFLOAT3& position)
{
	g_Front = world_directional;
	g_Position = position;
}

void LightCamera_Finalize()
{
}

void LightCamera_SetPosition(const DirectX::XMFLOAT3& position)
{
	g_Position = position;
}

void LightCamera_SetFront(const DirectX::XMFLOAT3& front)
{
	g_Front = front;
}

const DirectX::XMMATRIX LightCamera_GetViewMatrix()
{
	return XMMatrixLookToLH(XMLoadFloat3(&g_Position),XMLoadFloat3(&g_Front),XMVectorSet(0.0f,1.0f,0.0f,0.0f));
}

const DirectX::XMMATRIX LightCamera_GetProjectionMatrix()
{
	//XMMATRIX proj = XMMatrixOrthographicOffCenterLH(-10.0f, 10.0f, -10.0f, 10.0f, 0.1f, 1000.0f);

	return XMMatrixPerspectiveFovLH(1.0f, 1, 0.1, 200.0f);;
}
