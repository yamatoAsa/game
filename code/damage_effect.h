#ifndef DAMAGE_EFFECT_H
#define DAMAGE_EFFECT_H

// 被弾エフェクト（画面フラッシュ）
class DamageEffect
{
public:
    void Initialize();
    void Update(double dt);
    void Draw() const;

    // 被弾時に呼ぶ
    void Trigger();

private:
    float m_timer{ 0.0f };
    float m_duration{ 0.25f }; // 表示時間
    int g_WhiteTex{ -1 };
};

extern DamageEffect g_DamageEffect;

#endif // DAMAGE_EFFECT_H
