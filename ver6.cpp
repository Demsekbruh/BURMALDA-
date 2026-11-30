#include <iostream>
#include <vector>
#include <string>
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

struct Point {
    int x, y;
};

// Коды цветов (ANSI)
enum Color {
    DARK_GRAY = 90,
    RED = 91,
    GREEN = 92,
    YELLOW = 93,
    MAGENTA = 95,
    CYAN = 96,
    WHITE = 97
};

void setColor(int color) {
    cout << "\033[" << color << "m";
}

void resetColor() {
    cout << "\033[0m";
}

void hideCursor() {
    cout << "\033[?25l" << flush;
}

void showCursor() {
    cout << "\033[?25h" << flush;
}

void resetCursor() {
    cout << "\033[H";
}

void clearScreen() {
    cout << "\033[2J\033[H" << flush;
}

void sleepMs(int ms) {
    this_thread::sleep_for(chrono::milliseconds(ms));
}

// Кроссплатформенный ввод без ожидания Enter
#ifdef _WIN32
void initTerminal() {
    // Включаем поддержку ANSI-кодов в консоли Windows 10/11
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void restoreTerminal() {
    showCursor();
    resetColor();
}

int getChar() {
    return _getch();
}

bool keyPressed() {
    return _kbhit() != 0;
}
#else
static struct termios origTermios;

void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &origTermios);
    showCursor();
    resetColor();
}

void initTerminal() {
    tcgetattr(STDIN_FILENO, &origTermios);
    atexit(restoreTerminal); // Гарантированный возврат настроек терминала при выходе

    struct termios raw = origTermios;
    raw.c_lflag &= ~(ICANON | ECHO); // Отключаем буферизацию строк и вывод символов
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

int getChar() {
    unsigned char ch;
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        return ch;
    }
    return 0;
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

// Очистка буфера нажатий
void flushInput() {
    while (keyPressed()) {
        getChar();
    }
}

bool isValid(const vector<string> &map, int x, int y) {
    return y >= 0 && y < static_cast<int>(map.size()) &&
           x >= 0 && x < static_cast<int>(map[y].size());
}

Point findOtherTeleport(const vector<string> &map, Point current) {
    for (int y = 0; y < static_cast<int>(map.size()); y++) {
        for (int x = 0; x < static_cast<int>(map[y].size()); x++) {
            if (map[y][x] == 'O' && (x != current.x || y != current.y)) {
                return {x, y};
            }
        }
    }
    return current;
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

int main() {
    initTerminal();
    hideCursor();
    clearScreen();

    vector<vector<string> > levels = {
        {
            "##################",
            "#......#.........#",
            "#......#.#######.#",
            "######.#.#O......#",
            "#....#.#.#########",
            "#.##...#....#O...#",
            "#.#########.####.#",
            "#...........#....#",
            "#.####.######.####",
            "#....$.#$...#....#",
            "########.........#",
            "##################"
        },
        {
            "#########################",
            "#......#########^.......#",
            "#.    .^^^^^^^^^^.#####.#",
            "#.................####..#",
            "##################^^^^.##",
            "######....#...####....$.#",
            "######. #.#.#.####.######",
            "#......$#.#.#.####......#",
            "#.#######...#........##.#",
            "#.#####.###########^.  .#",
            "#.......###########^...$#",
            "#########################"
        },
        {
            "####################",
            "#@...#.........#...#",
            "#.##.#.#.#####.#.#.#",
            "#.#..#.#.....#.#.#.#",
            "#.#.##.#.###.#.#.#.#",
            "#.#....#.#+#.#.#.#.#",
            "#.####.#.#.#.#.#.#.#",
            "#....O.#...#.....#%#",
            "#%#####$###+#####..#",
            "#.O...#.#.#.#......#",
            "#.###.#.#.#.######.#",
            "#.#...#.#.#........#",
            "#.#.###.#.#####.####",
            "#.#.....#.....#....#",
            "#.###########.#.##.#",
            "#......%......#.#..#",
            "#%####.########.#..#",
            "#.#$.#.....#...#..%#",
            "#.#..#######.###.#.#",
            "#....%.......%...#.#",
            "####################"
        },
        {"###############################",
            "#.....+#^^^^^^######$##########",
            "#.     .......######.##########",
            "#.      #####.####...##########",
            "##     $#####.####.#.##########",
            "#############...#.......^######",
            "############....#..### .^######",
            "##+$......##....####....#######",
            "#########%##...#####.##########",
            "#O#.......##$..#####.##########",
            "#.#######.####.#####..%   $+###",
            "#.#######.###$.##.....#########",
            "#.#######O###.....#^^^#########",
            "#.###########.. ###############",
            "#.............. ###############",
            "###############################"
        }
    };

    int currentLevel = 0;
    int totalBonusScore = 0;

    while (currentLevel < static_cast<int>(levels.size())) {
        vector<string> map = levels[currentLevel];
        Point player = {1, 1};
        int dotsCollected = 0;
        int totalDots = 0;
        int levelBonus = 0;

        for (const auto &row: map) {
            for (char cell: row) {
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

#ifdef _WIN32
            if (key == 224 || key == 0) {
                key = getChar();
                if (key == 72) dy = -1;
                else if (key == 80) dy = 1;
                else if (key == 75) dx = -1;
                else if (key == 77) dx = 1;
            } else {
                if (key == 'w' || key == 'W' || key == 230 || key == 150) dy = -1;
                else if (key == 's' || key == 'S' || key == 235 || key == 155) dy = 1;
                else if (key == 'a' || key == 'A' || key == 228 || key == 148) dx = -1;
                else if (key == 'd' || key == 'D' || key == 162 || key == 130) dx = 1;
                else if (key == 'r' || key == 'R' || key == 170 || key == 138) {
                    restartLevel = true;
                    break;
                } else if (key == 'q' || key == 'Q' || key == 169 || key == 137) {
                    quitGame = true;
                    break;
                } else continue;
            }
#else
            // Обработка стрелок в Linux (ESC-последовательность: 27 -> 91 -> код)
            if (key == 27) {
                if (keyPressed() && getChar() == 91) {
                    int arrow = getChar();
                    if (arrow == 65) dy = -1; // Вверх
                    else if (arrow == 66) dy = 1; // Вниз
                    else if (arrow == 68) dx = -1; // Влево
                    else if (arrow == 67) dx = 1; // Вправо
                } else {
                    continue;
                }
            } else {
                if (key == 'w' || key == 'W') dy = -1;
                else if (key == 's' || key == 'S') dy = 1;
                else if (key == 'a' || key == 'A') dx = -1;
                else if (key == 'd' || key == 'D') dx = 1;
                else if (key == 'r' || key == 'R') {
                    restartLevel = true;
                    break;
                } else if (key == 'q' || key == 'Q') {
                    quitGame = true;
                    break;
                } else continue;
            }
#endif

            // МЕХАНИКА СКОЛЬЖЕНИЯ
            while (true) {
                int nextX = player.x + dx;
                int nextY = player.y + dy;

                if (!isValid(map, nextX, nextY)) break;

                char nextCell = map[nextY][nextX];

                if (nextCell == '#') {
                    break;
                }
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
                    drawMap(map, player, dotsCollected, totalDots, totalBonusScore + levelBonus, currentLevel + 1);
                    sleepMs(60);
                    player = findOtherTeleport(map, player);
                }

                drawMap(map, player, dotsCollected, totalDots, totalBonusScore + levelBonus, currentLevel + 1);
                sleepMs(25);
            }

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
