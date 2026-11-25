#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include <windows.h>

using namespace std;

struct Point {
    int x, y;
};

// Цвета консоли Windows
enum Color {
    DARK_GRAY = 8,
    GREEN = 10,
    CYAN = 11,
    RED = 12,
    YELLOW = 14,
    WHITE = 15
};

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void resetCursor() {
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
}

// Очистка буфера нажатий, чтобы игрок не "закликивал" ходы во время полета
void flushInput() {
    while (_kbhit()) {
        _getch();
    }
}

void drawMap(const vector<string>& map, Point player, int dotsCollected, int totalDots, int bonusScore) {
    resetCursor();

    setColor(WHITE);
    cout << "Dots: " << dotsCollected << "/" << totalDots
         << " | Bonus: " << bonusScore
         << " | WASD/Arrows - slide, Q - quit   \n\n";

    for (size_t y = 0; y < map.size(); y++) {
        for (size_t x = 0; x < map[y].size(); x++) {
            if (static_cast<int>(x) == player.x && static_cast<int>(y) == player.y) {
                setColor(YELLOW);
                cout << '@';
            } else {
                char cell = map[y][x];
                if (cell == '#') setColor(CYAN);
                else if (cell == '.') setColor(WHITE);
                else if (cell == '$') setColor(GREEN);
                else if (cell == '^') setColor(RED);
                else setColor(DARK_GRAY);

                cout << cell;
            }
        }
        cout << '\n';
    }
    setColor(WHITE);
}

int main() {
    hideCursor();

    // '#' - стена, '.' - точка, '$' - монета, '^' - шипы
    vector<string> map = {
        "############",
        "#..........#",
        "#.##..#..^.#",
        "#.....#....#",
        "#..#..$..#.#",
        "#..####....#",
        "#.......^..#",
        "############"
    };

    Point player = {1, 1};
    int dotsCollected = 0;
    int totalDots = 0;
    int bonusScore = 0;

    // Подсчитываем все точки на уровне
    for (const auto& row : map) {
        for (char cell : row) {
            if (cell == '.') totalDots++;
        }
    }

    // ИСПРАВЛЕНИЕ: Сразу собираем точку на стартовой позиции
    if (map[player.y][player.x] == '.') {
        map[player.y][player.x] = ' ';
        dotsCollected++;
    }

    bool isRunning = true;
    bool isDead = false;

    while (isRunning) {
        drawMap(map, player, dotsCollected, totalDots, bonusScore);

        if (isDead) {
            setColor(RED);
            cout << "\nGame Over! You hit a spike! Press any key to exit...";
            setColor(WHITE);
            _getch();
            break;
        }

        if (dotsCollected == totalDots) {
            setColor(GREEN);
            cout << "\nLevel Complete! Total Score: " << (dotsCollected * 10 + bonusScore) << ". Press any key...";
            setColor(WHITE);
            _getch();
            break;
        }

        int key = _getch();
        int dx = 0, dy = 0;

        // Обработка стрелок (возвращают 224 или 0, затем код клавиши)
        if (key == 224 || key == 0) {
            key = _getch();
            if (key == 72) dy = -1;      // Стрелка вверх
            else if (key == 80) dy = 1;  // Стрелка вниз
            else if (key == 75) dx = -1; // Стрелка влево
            else if (key == 77) dx = 1;  // Стрелка вправо
        } else {
            if (key == 'w' || key == 'W') dy = -1;
            else if (key == 's' || key == 'S') dy = 1;
            else if (key == 'a' || key == 'A') dx = -1;
            else if (key == 'd' || key == 'D') dx = 1;
            else if (key == 'q' || key == 'Q') break;
            else continue;
        }

        // МЕХАНИКА СКОЛЬЖЕНИЯ
        while (map[player.y + dy][player.x + dx] != '#') {
            player.x += dx;
            player.y += dy;

            char currentCell = map[player.y][player.x];

            // Сбор обычных точек
            if (currentCell == '.') {
                map[player.y][player.x] = ' ';
                dotsCollected++;
            }
            // Сбор монет
            else if (currentCell == '$') {
                map[player.y][player.x] = ' ';
                bonusScore += 50;
            }
            // Столкновение с шипами
            else if (currentCell == '^') {
                isDead = true;
                break; // Прерываем полет
            }

            // [МЕСТО ДЛЯ НОВОВВЕДЕНИЙ 1]: Проверка на телепорты ('O') или ускорители во время полета

            drawMap(map, player, dotsCollected, totalDots, bonusScore);
            Sleep(25);
        }

        // [МЕСТО ДЛЯ НОВОВВЕДЕНИЙ 2]: Срабатывание батутов (меняют dx/dy) или хрупких стен при остановке

        flushInput(); // Очищаем буфер от нажатий, сделанных во время скольжения
    }

    return 0;
}
