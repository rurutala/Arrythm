#pragma once
#include "GameTypes.h"
#include "ScoreManager.h"
#include "Arrow.h"
#include <vector>

// 画面表示管理（ダブルバッファリング対応）
class DisplayManager {
private:
    static const int GAME_WIDTH = 80;
    static const int GAME_HEIGHT = 25;
    static const int TARGET_X = 5;
    
    char screenBuffer[GAME_HEIGHT][81]; // 画面バッファ
    char prevBuffer[GAME_HEIGHT][81];   // 前フレームバッファ
    
    int GetArrowLane(ArrowType type) const;
    
public:
    DisplayManager();
    
    void ClearScreen();
    void RenderGame(const ScoreManager& score);
    void RenderArrows(const std::vector<Arrow*>& arrows);
    void FlushBuffer(const ScoreManager& score);
    void ShowTitle();
    void ShowResult(const ScoreManager& score);
    
    int GetTargetX() const;
};