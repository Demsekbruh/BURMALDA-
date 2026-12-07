#pragma once
#include <vector>
#include <string>

struct Point {
    int x, y;
};

enum Color {
    DARK_GRAY = 90,
    RED = 91,
    GREEN = 92,
    YELLOW = 93,
    MAGENTA = 95,
    CYAN = 96,
    WHITE = 97
};

void setColor(int color);
void resetColor();
void hideCursor();
void showCursor();
void resetCursor();
void clearScreen();
void sleepMs(int ms);

void initTerminal();
void restoreTerminal();
int getChar();
bool keyPressed();
void flushInput();

void drawMap(const std::vector<std::string> &map, Point player, int dotsCollected, int totalDots, int bonusScore, int levelNum);
