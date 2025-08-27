#pragma once

// ƒQ[ƒ€ó‘ÔŠÇ—
enum class GameState {
    TITLE,
    TUTORIAL,
    PLAYING,
    RESULT,
    EXIT
};

// –îˆó‚Ìí—Ş
enum class ArrowType {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

// ”»’èŒ‹‰Ê
enum class HitResult {
    PERFECT,
    GOOD,
    MISS
};