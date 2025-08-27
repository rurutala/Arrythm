#pragma once
#include "GameTypes.h"

// ‹ï‘Ì“I‚È–îˆóƒNƒ‰ƒX
class Arrow {
private:
    ArrowType type;
    int x;
    bool active;
    char symbol;
    
public:
    Arrow();
    Arrow(ArrowType t, int startX);
    
    void Update();
    void Render(char buffer[][81], int y) const;
    ArrowType GetType() const;
    int GetX() const;
    bool IsActive() const;
    void SetActive(bool a);
    HitResult CheckHit(int targetX) const;
};