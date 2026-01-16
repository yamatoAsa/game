// Direct3Dの初期化関連 [direct3d.h]

#ifndef DIRECT3D_H
#define DIRECT3D_H


#include <Windows.h>
#include <d3d11.h>
#include <DirectXMath.h>

// セーフリリースマクロ
#define SAFE_RELEASE(o) if (o) { (o)->Release(); o = NULL; }


bool Direct3D_Initialize(HWND hWnd); // Direct3Dの初期化
void Direct3D_Finalize(); // Direct3Dの終了処理

void Direct3D_Clear(); // バックバッファのクリア
void Direct3D_Present(); // バックバッファの表示

// ビューポート設定
void Direct3D_SetViewport(float x, float y, float w, float h,
    float minDepth = 0.0f, float maxDepth = 1.0f);

// 全画面に戻す
void Direct3D_ResetViewport();

// バックバッファの大きさの取得
unsigned int Direct3D_GetBackBufferWidth(); // 幅
unsigned int Direct3D_GetBackBufferHeight(); // 高さ

// Direct3Dデバイスの取得
ID3D11Device* Direct3D_GetDevice();

// Direct3Dデバイスコンテキストの取得
ID3D11DeviceContext* Direct3D_GetContext();

// αブレンド設定関数
void Direct3D_SetAlphaBlendTransparent(); // 透過処理
void Direct3D_SetAlphaBlendAdd();         // 加算合成

//深度バッファの設定
void Direct3D_SetDepthEnable(bool enable);

//深度バッファの設定 skybox用
void Direct3D_SetDepthSkybox();
void Direct3D_SetRasterizerDefault();

//　ビューポート行列の作成
DirectX::XMMATRIX Direct3D_MatrixViewport();

// バックバッファへのレンダリングに切り替える
void Direct3D_SetBackBuffer();

void Direct3D_ClearBackBuffer();

// バックバッファのクリア
void Direct3D_ClearOffScreen();

// スクリーン座標から3D座標
DirectX::XMFLOAT3 Direct3D_ScreenToWorld(int x, int y, float depth, const DirectX::XMFLOAT4X4& view, const DirectX::XMFLOAT4X4& projection);

// テクスチャへのレンダリングに切り替える
void Direct3D_SetOffScreen();

// オフスクリーンレンダリングテクスチャの設定
void Direct3D_SetOffScrrenTexture(int slot);

// 深度情報バッファのクリア
void Direct3D_ClearDepth();

// 深度情報へのレンダリングに切り替える
void Direct3D_SetDepth();

// 深度情報レンダリングテクスチャの設定
void Direct3D_SetDepthTexture(int slot);

void Direct3D_SetLightViewProjectionMatrix(const DirectX::XMMATRIX & matrix);


#endif // DIRECT3D_H