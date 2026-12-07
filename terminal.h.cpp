#include "terminal.h"
#include <iostream>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdio>
#endif

using namespace std;

void setColor(int color) { cout << "\033[" << color << "m"; }
void resetColor() { cout << "\033[0m"; }
void hideCursor() { cout << "\033[?25l" << flush; }
void showCursor() { cout << "\033[?25h" << flush; }
void resetCursor() { cout << "\033[H"; }
void clearScreen() { cout << "\033[2J\033[H" << flush; }
void sleepMs(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }

#ifdef _WIN32
void initTerminal() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void restoreTerminal() {
    showCursor();
    resetColor();
}

int getChar() { return _getch(); }
bool keyPressed() { return _kbhit() != 0; }
#else
static struct termios origTermios;

void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &origTermios);
    showCursor();
    resetColor();
}

void initTerminal() {
    tcgetattr(STDIN_FILENO, &origTermios);
    atexit(restoreTerminal);
    struct termios raw = origTermios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

int getChar() {
    unsigned char ch;
    return (read(STDIN_FILENO, &ch, 1) == 1) ? ch : 0;
}

bool keyPressed() {
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return true;
    }
    return false;
}
#endif

void flushInput() {
    while (keyPressed()) getChar();
}

void drawMap(const vector<string> &map, Point player, int dotsCollected, int totalDots, int bonusScore, int levelNum) {
    resetCursor();
    setColor(WHITE);
    cout << "Level: " << levelNum
         << " | Dots: " << dotsCollected << "/" << totalDots
         << " | Bonus: " << bonusScore
         << " | WASD/Arrows - slide, R - restart, Q - quit   \n\n";

    for (size_t y = 0; y < map.size(); y++) {
        for (size_t x = 0; x < map[y].size(); x++) {
            if (static_cast<int>(x) == player.x && static_cast<int>(y) == player.y) {
                setColor(YELLOW);
                cout << '@';
            } else {
                char cell = map[y][x];
                if (cell == '#') setColor(CYAN);
                else if (cell == '%') setColor(DARK_GRAY);
                else if (cell == '+') setColor(GREEN);
                else if (cell == 'O') setColor(MAGENTA);
                else if (cell == '.') setColor(WHITE);
                else if (cell == '$') setColor(YELLOW);
                else if (cell == '^') setColor(RED);
                else setColor(DARK_GRAY);
                cout << cell;
            }
        }
        cout << '\n';
    }
    resetColor();
    cout << flush;
}
