#pragma once



void InitAudio();
void UninitAudio();


int LoadAudio(const char* FileName);
void UnloadAudio(int Index);
void PlayAudio(int Index, bool Loop = false);
void StopAudio(int Index);
void StopAllBGM();

// ガードSE
extern int g_SE_GUARD;
// ヒットSE
extern int g_SE_HIT;
// ショットSE
extern int g_SE_SHOT;
// ショットSE2
extern int g_SE_SHOT2;

// 爆発SE
extern int g_SE_EXPLOSION;

// 通常時
extern int g_BGM_Default;

// Alert時
extern int g_BGM_Alert;

// Battle時
extern int g_BGM_Battle;
