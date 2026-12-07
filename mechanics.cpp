#include "mechanics.h"
#include "levels.h"

using namespace std;

InputAction parseInput(int key, int &dx, int &dy) {
    dx = 0; dy = 0;
#ifdef _WIN32
    if (key == 224 || key == 0) {
        key = getChar();
        if (key == 72) dy = -1;
        else if (key == 80) dy = 1;
        else if (key == 75) dx = -1;
        else if (key == 77) dx = 1;
        return (dx != 0 || dy != 0) ? MOVE : NONE;
    } else {
        if (key == 'w' || key == 'W' || key == 230 || key == 150) dy = -1;
        else if (key == 's' || key == 'S' || key == 235 || key == 155) dy = 1;
        else if (key == 'a' || key == 'A' || key == 228 || key == 148) dx = -1;
        else if (key == 'd' || key == 'D' || key == 162 || key == 130) dx = 1;
        else if (key == 'r' || key == 'R' || key == 170 || key == 138) return RESTART;
        else if (key == 'q' || key == 'Q' || key == 169 || key == 137) return QUIT;
        return (dx != 0 || dy != 0) ? MOVE : NONE;
    }
#else
    if (key == 27) {
        if (keyPressed() && getChar() == 91) {
            int arrow = getChar();
            if (arrow == 65) dy = -1;
            else if (arrow == 66) dy = 1;
            else if (arrow == 68) dx = -1;
            else if (arrow == 67) dx = 1;
            return (dx != 0 || dy != 0) ? MOVE : NONE;
        }
        return NONE;
    } else {
        if (key == 'w' || key == 'W') dy = -1;
        else if (key == 's' || key == 'S') dy = 1;
        else if (key == 'a' || key == 'A') dx = -1;
        else if (key == 'd' || key == 'D') dx = 1;
        else if (key == 'r' || key == 'R') return RESTART;
        else if (key == 'q' || key == 'Q') return QUIT;
        return (dx != 0 || dy != 0) ? MOVE : NONE;
    }
#endif
}

void slidePlayer(vector<string> &map, Point &player, int dx, int dy,
                 int &dotsCollected, int totalDots, int totalBonusScore,
                 int &levelBonus, int levelNum, bool &isDead) {
    while (true) {
        int nextX = player.x + dx;
        int nextY = player.y + dy;

        if (!isValid(map, nextX, nextY)) break;

        char nextCell = map[nextY][nextX];
        if (nextCell == '#') break;
        if (nextCell == '%') {
            map[nextY][nextX] = ' ';
            break;
        }
        if (nextCell == '+') {
            dx = -dx;
            dy = -dy;
            sleepMs(40);
            continue;
        }

        player.x = nextX;
        player.y = nextY;

        if (nextCell == '.') {
            map[player.y][player.x] = ' ';
            dotsCollected++;
        } else if (nextCell == '$') {
            map[player.y][player.x] = ' ';
            levelBonus += 50;
        } else if (nextCell == '^') {
            isDead = true;
            break;
        } else if (nextCell == 'O') {
            drawMap(map, player, dotsCollected, totalDots, totalBonusScore + levelBonus, levelNum);
            sleepMs(60);
            player = findOtherTeleport(map, player);
        }

        drawMap(map, player, dotsCollected, totalDots, totalBonusScore + levelBonus, levelNum);
        sleepMs(25);
    }
}
