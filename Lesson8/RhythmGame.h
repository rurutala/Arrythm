#pragma once
#include "GameTypes.h"
#include "ScoreManager.h"
#include "DisplayManager.h"
#include "Arrow.h"
#include "PoolAllocator.h"
#include <vector>
#include <thread>
#include <atomic>
#include <algorithm>
#include <memory>

// ゲーム管理クラス
class RhythmGame {
private:
    GameState currentState;
    ScoreManager scoreManager;
    DisplayManager displayManager;
    PoolAllocator<Arrow, 100> arrowPool;
    std::vector<Arrow*> activeArrows;

    // スレッド関連
    std::atomic<bool> gameRunning;
    std::thread gameThread;
    
    // ゲーム設定
    int frameCounter;
    int missCount;              
    int arrowSpawnInterval;     
    ArrowType lastArrowType;    
    int consecutiveCount;
    
    // プライベートメソッド
    void HandleTitle();
    void HandleResult();
    void StartGame();
    void HandleGame();
    void GameLoop();
    void UpdateGame();
    void RenderGame();
    void SpawnArrow();
    void SpawnSingleArrow();        
    void SpawnMultipleArrows(int count);  
    void StartConsecutiveGeneration();    
    void ContinueConsecutiveGeneration();
    ArrowType GetArrowTypeFromKey(int key);
    void ProcessInput(ArrowType inputType);
    void ResetGame();
    void UpdateDifficulty();   
    bool CheckGameOver();      
    
public:
    RhythmGame();
    ~RhythmGame();
    
    void Run();
};