#include <windows.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <io.h>
#include <conio.h>
#include <stdio.h>
#include <iostream>
#include <exception>
#include "RhythmGame.h"

int main()
{

    // エスケープシーケンスを有効に
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hStdOut, &mode);
    SetConsoleMode(hStdOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);


    // カーソルを消す
    printf("\x1b[?25l");

    // 乱数初期化
    srand(static_cast<unsigned int>(time(nullptr)));

    try {
        //ゲーム開始
        RhythmGame game;
        game.Run();
    }
    catch (const std::exception& e) {
        printf("Error: %s\n", e.what());
    }

    // カーソルを表示
    printf("\x1b[?25h");
    printf("\x1b[2J\x1b[H"); // 画面クリア
    
    return EXIT_SUCCESS;
}
