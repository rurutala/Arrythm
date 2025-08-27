#pragma once
#include "GameTypes.h"

// ゲームスコア管理
class ScoreManager {
private:
    int score;
    int combo;
    int maxCombo;
    int perfect;
    int good;
    int miss;
    
public:
    ScoreManager();
    
    void AddScore(HitResult result);
    int GetMultiplier() const;
    
    int GetScore() const;
    int GetCombo() const;
    int GetMaxCombo() const;
    int GetPerfect() const;
    int GetGood() const;
    int GetMiss() const;
};