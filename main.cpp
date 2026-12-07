#include <iostream>
#include "terminal.h"
#include "levels.h"
#include "mechanics.h"

using namespace std;

int main() {
    initTerminal();
    hideCursor();
    clearScreen();

    vector<vector<string>> levels = getLevels();
    int currentLevel = 0;
    int totalBonusScore = 0;

    while (currentLevel < static_cast<int>(levels.size())) {
        vector<string> map = levels[currentLevel];
        Point player = {1, 1};
        int dotsCollected = 0;
        int totalDots = 0;
        int levelBonus = 0;

        for (const auto &row : map) {
            for (char cell : row) {
                if (cell == '.') totalDots++;
            }
        }

        if (map[player.y][player.x] == '.') {
            map[player.y][player.x] = ' ';
            dotsCollected++;
        }

        bool isDead = false;
        bool restartLevel = false;
        bool quitGame = false;

        while (true) {
            drawMap(map, player, dotsCollected, totalDots, totalBonusScore + levelBonus, currentLevel + 1);

            if (isDead) {
                setColor(RED);
                cout << "\nGame Over! Hit a spike! Press 'R' to retry or 'Q' to quit...   " << flush;
                resetColor();
                int c = getChar();
                if (c == 'r' || c == 'R') {
                    restartLevel = true;
                    break;
                } else {
                    quitGame = true;
                    break;
                }
            }

            if (dotsCollected == totalDots) {
                totalBonusScore += levelBonus + (dotsCollected * 10);
                setColor(GREEN);
                cout << "\nLevel Complete! Press any key for next level...                 " << flush;
                resetColor();
                getChar();
                currentLevel++;
                clearScreen();
                break;
            }

            int key = getChar();
            int dx = 0, dy = 0;
            InputAction action = parseInput(key, dx, dy);

            if (action == RESTART) { restartLevel = true; break; }
            if (action == QUIT) { quitGame = true; break; }
            if (action == NONE) continue;

            slidePlayer(map, player, dx, dy, dotsCollected, totalDots, totalBonusScore, levelBonus, currentLevel + 1, isDead);
            flushInput();
        }
        if (quitGame) break;
        if (restartLevel) clearScreen();
    }

    clearScreen();
    setColor(YELLOW);
    cout << "Thanks for playing! Final Score: " << totalBonusScore << "\n";
    setColor(WHITE);
    cout << "\nPress any key to exit..." << flush;
    flushInput();
    getChar();
    restoreTerminal();
    return 0;
}
