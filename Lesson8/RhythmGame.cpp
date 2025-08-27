#include "RhythmGame.h"
#include <conio.h>
#include <chrono>
#include <cstdlib>

// コンストラクタとデストラクタ
RhythmGame::RhythmGame() : currentState(GameState::TITLE), gameRunning(false), frameCounter(0), 
                           missCount(0), arrowSpawnInterval(40), 
                           lastArrowType(ArrowType::UP), consecutiveCount(0) {}

RhythmGame::~RhythmGame() {
    if (gameThread.joinable()) {
        gameRunning = false;
        gameThread.join();
    }
}


// ゲームのメインループ(状態遷移)
void RhythmGame::Run() {
    while (currentState != GameState::EXIT) {
        switch (currentState) {
        case GameState::TITLE:
            HandleTitle();
            break;
        case GameState::PLAYING:
            HandleGame();
            break;
        case GameState::RESULT:
            HandleResult();
            break;
        }
    }
}

// タイトル画面の処理
void RhythmGame::HandleTitle() {
    displayManager.ShowTitle();
    int key = _getch();

    displayManager.ClearScreen();
    switch (key) {
    case ' ':
        currentState = GameState::PLAYING;
        StartGame();
        break;
    case 'q':
    case 'Q':
        currentState = GameState::EXIT;
        break;
    }
}

// リザルト画面の処理
void RhythmGame::HandleResult() {
    displayManager.ShowResult(scoreManager);
    int key = _getch();

    displayManager.ClearScreen();
    switch (key) {
    case ' ':
        ResetGame();
        currentState = GameState::PLAYING;
        StartGame();
        break;
    case 'q':
    case 'Q':
        currentState = GameState::EXIT;
        break;
    }
}

// ゲーム開始の初期化
void RhythmGame::StartGame() {
    displayManager.ClearScreen();
    gameRunning = true;
    gameThread = std::thread(&RhythmGame::GameLoop, this);//ゲームの進行は並列で実行
}

// ゲームのメイン入力処理
void RhythmGame::HandleGame() {
    if (_kbhit()) {
        int key = _getch();
        if (key == 'q' || key == 'Q') {
            gameRunning = false;
            if (gameThread.joinable()) {
                gameThread.join();
            }
            currentState = GameState::RESULT;
            return;
        }
        
		ArrowType inputType = GetArrowTypeFromKey(key);//入力から矢印のタイプを取得
        if (inputType != (ArrowType)-1) {
            ProcessInput(inputType);
        }
    }
    
    if (!gameRunning && gameThread.joinable()) {
        gameThread.join();
        currentState = GameState::RESULT;
    }
}

// ゲーム中の処理(入力と並列)
void RhythmGame::GameLoop() {
    auto lastTime = std::chrono::steady_clock::now();
    const auto targetFrameTime = std::chrono::milliseconds(50); 
    
    while (gameRunning) {
        auto currentTime = std::chrono::steady_clock::now();
        if (currentTime - lastTime >= targetFrameTime) {
            UpdateGame();
            RenderGame();
            lastTime = currentTime;
            
            frameCounter++;
            
            // ゲームオーバー判定
            if (CheckGameOver()) {
                gameRunning = false;
            }
            
            // 最大時間での自動終了
            if (frameCounter > 2400) { 
                gameRunning = false;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void RhythmGame::UpdateGame() {
    // 難易度調整
    UpdateDifficulty();
    
    // 矢印生成
    if (frameCounter % arrowSpawnInterval == 0) {
        SpawnArrow();
    }
    
    // アクティブな矢印を更新
    for (auto it = activeArrows.begin(); it != activeArrows.end();) {
        (*it)->Update();
        if (!(*it)->IsActive()) {
            if ((*it)->GetX() < displayManager.GetTargetX() - 5) {
                scoreManager.AddScore(HitResult::MISS);
                missCount++;
            }
            arrowPool.Free(*it);
            it = activeArrows.erase(it);
        } else {
            ++it;
        }
    }
}

void RhythmGame::UpdateDifficulty() {
    // 10秒ごとに難易度を上げる
    int difficultyLevel = frameCounter / 200;
    arrowSpawnInterval = 40 - (difficultyLevel * 4);
    
    // 最小間隔の制限
    if (arrowSpawnInterval < 4) {
        arrowSpawnInterval = 4;
    }
}

bool RhythmGame::CheckGameOver() {
    // 5回ミスでゲームオーバー
    return missCount >= 5;
}

void RhythmGame::RenderGame() {
    // 描画順序の修正
    // 1. ゲームフィールドをバッファに描画
    displayManager.RenderGame(scoreManager);
    
    // 2. 矢印をバッファに描画
    displayManager.RenderArrows(activeArrows);
    
    // 3. バッファを画面に出力
    displayManager.FlushBuffer(scoreManager);
    
    fflush(stdout);
}

void RhythmGame::SpawnArrow() {
    // 矢印生成パターンの決定
    int patternRoll = rand() % 100;
    
    if (patternRoll < 15) {
        // 15%の確率で同時生成（2つの異なる方向）
        SpawnMultipleArrows(2);
    } else if (patternRoll < 25 && consecutiveCount == 0) {
        // 10%の確率で連続生成開始（同じ方向を2-3回）
        StartConsecutiveGeneration();
    } else if (consecutiveCount > 0) {
        // 連続生成中の場合
        ContinueConsecutiveGeneration();
    } else {
        // 通常の単一生成（75%の確率）
        SpawnSingleArrow();
    }
}

void RhythmGame::SpawnSingleArrow() {
    ArrowType type = static_cast<ArrowType>(rand() % 4);
    Arrow* newArrow = arrowPool.Alloc();
    if (newArrow) {
        *newArrow = Arrow(type, 75);
        activeArrows.push_back(newArrow);
        lastArrowType = type;
    }
}

void RhythmGame::SpawnMultipleArrows(int count) {
    std::vector<ArrowType> usedTypes;
    
    for (int i = 0; i < count; ++i) {
        ArrowType type;
        int attempts = 0;
        
        // 重複しない矢印タイプを選択
        do {
            type = static_cast<ArrowType>(rand() % 4);
            attempts++;
        } while (std::find(usedTypes.begin(), usedTypes.end(), type) != usedTypes.end() && attempts < 10);
        
        if (attempts < 10) {
            Arrow* newArrow = arrowPool.Alloc();
            if (newArrow) {
                *newArrow = Arrow(type, 75);
                activeArrows.push_back(newArrow);
                usedTypes.push_back(type);
                lastArrowType = type;
            }
        }
    }
}

void RhythmGame::StartConsecutiveGeneration() {
    ArrowType type;
    do {
        type = static_cast<ArrowType>(rand() % 4);
    } while (type == lastArrowType);
    
    consecutiveCount = 2 + (rand() % 2);
    
    Arrow* newArrow = arrowPool.Alloc();
    if (newArrow) {
        *newArrow = Arrow(type, 75);
        activeArrows.push_back(newArrow);
        lastArrowType = type;
        consecutiveCount--;
    }
}

void RhythmGame::ContinueConsecutiveGeneration() {
    Arrow* newArrow = arrowPool.Alloc();
    if (newArrow) {
        *newArrow = Arrow(lastArrowType, 75);
        activeArrows.push_back(newArrow);
        consecutiveCount--;
        
        if (consecutiveCount <= 0) {
            consecutiveCount = 0;
        }
    }
}

ArrowType RhythmGame::GetArrowTypeFromKey(int key) {
    // 特殊キーの場合
    if (key == 224) {
        key = _getch(); // 実際のキーコードを取得
        switch (key) {
        case 72: return ArrowType::UP;    // 上矢印
        case 80: return ArrowType::DOWN;  // 下矢印
        case 75: return ArrowType::LEFT;  // 左矢印
        case 77: return ArrowType::RIGHT; // 右矢印
        }
    }
    
    // 通常キー
    switch (key) {
    case 'w':
    case 'W':
        return ArrowType::UP;
    case 's':
    case 'S':
        return ArrowType::DOWN;
    case 'a':
    case 'A':
        return ArrowType::LEFT;
    case 'd':
    case 'D':
        return ArrowType::RIGHT;
    default:
        return (ArrowType)-1;
    }
}

// 入力と矢印の処理
void RhythmGame::ProcessInput(ArrowType inputType) {
    bool hit = false;
    for (auto it = activeArrows.begin(); it != activeArrows.end(); ++it) {
        if ((*it)->GetType() == inputType) {
            HitResult result = (*it)->CheckHit(displayManager.GetTargetX());
            if (result != HitResult::MISS) {
                scoreManager.AddScore(result);
                (*it)->SetActive(false);
                hit = true;
                break;
            }
        }
    }
    
    if (!hit) {
        scoreManager.AddScore(HitResult::MISS);
        missCount++; 
    }
}

void RhythmGame::ResetGame() {
    frameCounter = 0;
    missCount = 0;
    arrowSpawnInterval = 40;
    lastArrowType = ArrowType::UP;
    consecutiveCount = 0;
    scoreManager = ScoreManager();
    
    // アクティブな矢印をクリア
    for (Arrow* arrow : activeArrows) {
        arrowPool.Free(arrow);
    }
    activeArrows.clear();
}