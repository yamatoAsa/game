#ifndef HP_BAR_H
#define HP_BAR_H

//--------------------------------------
// Player HPバー（UI）
//--------------------------------------
class HPBar
{
public:
    void Initialize();
    void Draw(int hp, int maxHp) const;
};

#endif // HP_BAR_H
