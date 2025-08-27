#include "DisplayManager.h"
#include <cstring>
#include <cstdio>

DisplayManager::DisplayManager() {
    // バッファ初期化
    for (int i = 0; i < GAME_HEIGHT; i++) {
        memset(screenBuffer[i], ' ', 80);
        memset(prevBuffer[i], ' ', 80);
        screenBuffer[i][80] = '\0';
        prevBuffer[i][80] = '\0';
    }
}

void DisplayManager::ClearScreen() {
	system("cls");
    // 前フレームバッファもクリア
    for (int i = 0; i < GAME_HEIGHT; i++) {
        memset(prevBuffer[i], ' ', 80);
    }
}

void DisplayManager::RenderGame(const ScoreManager& /*score*/) {
    // バッファをクリア（毎回初期化）
    for (int y = 0; y < GAME_HEIGHT; y++) {
        for (int x = 0; x < GAME_WIDTH; x++) {
            screenBuffer[y][x] = ' ';
        }
    }
    
    // ゲームフィールド描画
    // 上下の境界線
    for (int x = 0; x < GAME_WIDTH; x++) {
        screenBuffer[0][x] = (x == 0) ? '+' : (x == GAME_WIDTH-1) ? '+' : '-';
        screenBuffer[GAME_HEIGHT-1][x] = (x == 0) ? '+' : (x == GAME_WIDTH-1) ? '+' : '-';
    }
    
    // 左右の境界線
    for (int y = 1; y < GAME_HEIGHT-1; y++) {
        screenBuffer[y][0] = '|';
        screenBuffer[y][GAME_WIDTH-1] = '|';
    }
    
    // ターゲットライン
    for (int y = 5; y < 20; y += 3) {
        if (y < GAME_HEIGHT-1) {
            screenBuffer[y][TARGET_X] = '|';
        }
    }
}

//ArrowのRenderを呼び出して矢印を描画
void DisplayManager::RenderArrows(const std::vector<Arrow*>& arrows) {
    for (const Arrow* arrow : arrows) {
        int lane = GetArrowLane(arrow->GetType());
        if (lane >= 0 && lane < GAME_HEIGHT) {
            arrow->Render(screenBuffer, lane);
        }
    }
}

void DisplayManager::FlushBuffer(const ScoreManager& score) {
    // バッファを画面に出力（変更された部分のみ）
    for (int y = 0; y < GAME_HEIGHT; y++) {
        for (int x = 0; x < GAME_WIDTH; x++) {
            if (screenBuffer[y][x] != prevBuffer[y][x]) {
                printf("\x1b[%d;%dH%c", y + 1, x + 1, screenBuffer[y][x]);
                prevBuffer[y][x] = screenBuffer[y][x];
            }
        }
    }

    // スコア表示
    printf("\x1b[2;%dH\x1b[97mScore: %d\x1b[0m        ", GAME_WIDTH + 5, score.GetScore());        
    printf("\x1b[4;%dH\x1b[97mCombo: %d\x1b[0m        ", GAME_WIDTH + 5, score.GetCombo());        
    printf("\x1b[6;%dH\x1b[97mMultiplier: x%d\x1b[0m   ", GAME_WIDTH + 5, score.GetMultiplier()); 
    printf("\x1b[8;%dH\x1b[93mPerfect: %d\x1b[0m      ", GAME_WIDTH + 5, score.GetPerfect());    
    printf("\x1b[10;%dH\x1b[94mGood: %d\x1b[0m         ", GAME_WIDTH + 5, score.GetGood());       
    printf("\x1b[12;%dH\x1b[91mMiss: %d/5\x1b[0m       ", GAME_WIDTH + 5, score.GetMiss());        

    // 操作説明
    printf("\x1b[15;%dHControls:", GAME_WIDTH + 5);
    printf("\x1b[16;%dHW/UP: Up", GAME_WIDTH + 5);
    printf("\x1b[17;%dHS/DOWN: Down", GAME_WIDTH + 5);
    printf("\x1b[18;%dHA/LEFT: Left", GAME_WIDTH + 5);
    printf("\x1b[19;%dHD/RIGHT: Right", GAME_WIDTH + 5);
    printf("\x1b[21;%dHQ: Quit", GAME_WIDTH + 5);

    // 残りミスメッセージ
    if (score.GetMiss() >= 4) {
        printf("\x1b[23;%dH\x1b[91m\x1b[5mDANGER! 1 Miss Left!\x1b[0m", GAME_WIDTH + 5);
    }
}

void DisplayManager::ShowTitle() {
    ClearScreen();
    
    printf("\x1b[3;19H\x1b[32m    _                    _   _               \x1b[0m");
    printf("\x1b[4;19H\x1b[32m   / \\   _ __ _ __ _   _| |_| |__  _ __ ___  \x1b[0m");
    printf("\x1b[5;19H\x1b[32m  / _ \\ | '__| '__| | | | __| '_ \\| '_ ` _ \\ \x1b[0m");
    printf("\x1b[6;19H\x1b[32m / ___ \\| |  | |  | |_| | |_| | | | | | | | |\x1b[0m");
    printf("\x1b[7;19H\x1b[32m/_/   \\_\\_|  |_|   \\__, |\\__|_| |_|_| |_| |_|\x1b[0m");
    printf("\x1b[8;19H\x1b[32m                   |___/                    \x1b[0m");
    
    printf("\x1b[11;25H+===============================+");
    printf("\x1b[12;25H|\x1b[97m         RHYTHM GAME           \x1b[0m|");
    printf("\x1b[13;25H|                               |");
    printf("\x1b[14;25H|\x1b[92m    Press SPACE to Start       \x1b[0m|");
    printf("\x1b[15;25H|\x1b[91m    Press Q to Exit            \x1b[0m|");
    printf("\x1b[16;25H+===============================+");
}

void DisplayManager::ShowResult(const ScoreManager& score) {
    ClearScreen();
    printf("\x1b[5;20H+===============================+");
    printf("\x1b[6;20H|           RESULT              |");
    printf("\x1b[7;20H|                               |");
    printf("\x1b[8;20H|  Final Score: %-8d     　 |", score.GetScore());
    printf("\x1b[9;20H|  Max Combo:   %-8d      　|", score.GetMaxCombo());
    printf("\x1b[10;20H|  Perfect:     %-8d      　|", score.GetPerfect());
    printf("\x1b[11;20H|  Good:        %-8d      　|", score.GetGood());
    printf("\x1b[12;20H|  Miss:        %-8d        |", score.GetMiss());
    printf("\x1b[13;20H|                               |");
    printf("\x1b[14;20H|  Press SPACE to Restart       |");
    printf("\x1b[15;20H|  Press Q to Exit              |");
    printf("\x1b[16;20H+===============================+");
}

int DisplayManager::GetTargetX() const { return TARGET_X; }

int DisplayManager::GetArrowLane(ArrowType type) const {
    switch (type) {
    case ArrowType::UP: return 5;
    case ArrowType::DOWN: return 8;
    case ArrowType::LEFT: return 11;
    case ArrowType::RIGHT: return 14;
    default: return 17;
    }
}