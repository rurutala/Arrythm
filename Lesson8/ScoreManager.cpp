#include "ScoreManager.h"

ScoreManager::ScoreManager() : score(0), combo(0), maxCombo(0), perfect(0), good(0), miss(0) {}

void ScoreManager::AddScore(HitResult result) {
    switch (result) {
    case HitResult::PERFECT:
        perfect++;
        combo++;
        score += 100 * GetMultiplier();
        break;
    case HitResult::GOOD:
        good++;
        combo++;
        score += 50 * GetMultiplier();
        break;
    case HitResult::MISS:
        miss++;
        if (combo > maxCombo) maxCombo = combo;
        combo = 0;
        break;
    }
}

int ScoreManager::GetMultiplier() const {
    if (combo >= 50) return 4;
    if (combo >= 30) return 3;
    if (combo >= 10) return 2;
    return 1;
}

int ScoreManager::GetScore() const { return score; }
int ScoreManager::GetCombo() const { return combo; }
int ScoreManager::GetMaxCombo() const { return maxCombo > combo ? maxCombo : combo; }
int ScoreManager::GetPerfect() const { return perfect; }
int ScoreManager::GetGood() const { return good; }
int ScoreManager::GetMiss() const { return miss; }