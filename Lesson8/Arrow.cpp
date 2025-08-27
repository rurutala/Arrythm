#include "Arrow.h"
#include <cstdlib>

//指定なしコンストラクタ
Arrow::Arrow() : type(ArrowType::UP), x(0), active(false), symbol('^') {}

//向き指定ありコンストラクタ
Arrow::Arrow(ArrowType t, int startX) : type(t), x(startX), active(true) {
    switch (type) {
    case ArrowType::UP: symbol = '^'; break;
    case ArrowType::DOWN: symbol = 'v'; break;
    case ArrowType::LEFT: symbol = '<'; break;
    case ArrowType::RIGHT: symbol = '>'; break;
    }
}

//矢印移動
void Arrow::Update() {
    if (active) {
        x--;
        if (x < -5) {
            active = false;
        }
    }
}

//矢印描画
void Arrow::Render(char buffer[][81], int y) const {
    if (active && x >= 1 && x < 79 && y >= 1 && y < 24) {
        buffer[y][x] = symbol;
    }
}

ArrowType Arrow::GetType() const { return type; }
int Arrow::GetX() const { return x; }
bool Arrow::IsActive() const { return active; }
void Arrow::SetActive(bool a) { active = a; }

HitResult Arrow::CheckHit(int targetX) const {
    int distance = abs(x - targetX);
    if (distance <= 1) return HitResult::PERFECT;
    if (distance <= 3) return HitResult::GOOD;
    return HitResult::MISS;
}