#ifndef RETICLE_H
#define RETICLE_H

// ƒŒƒeƒBƒNƒ‹
class Reticle
{
public:
    void Initialize();
    void Draw() const;

private:
    int m_textureId{ -1 };
};

#endif // RETICLE_H
