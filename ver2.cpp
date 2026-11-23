#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include <windows.h> // Для Sleep() и работы с курсором

using namespace std;

// Структура для удобного хранения координат
struct Point {
    int x, y;
};

// Скрываем мигающий курсор в консоли для красивой отрисовки
void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

// Перемещаем курсор в начало вместо мерцающего system("cls")
void resetCursor() {
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
}

void drawMap(const vector<string>& map, Point player, int score, int totalDots) {
    resetCursor();
    cout << "Score: " << score << "/" << totalDots << " | WASD - slide, Q - quit\n";

    for (int y = 0; y < map.size(); y++) {
        for (int x = 0; x < map[y].size(); x++) {
            if (x == player.x && y == player.y) {
                cout << '@';
            } else {
                cout << map[y][x];
            }
        }
        cout << '\n';
    }
}

int main() {
    hideCursor();

    vector<string> map = {
        "##########",
        "#........#",
        "#.##..#..#",
        "#.....#..#",
        "#..#.....#",
        "#..####..#",
        "#........#",
        "##########"
    };

    Point player = {1, 1};
    int score = 0;
    int totalDots = 0;

    // Подсчитываем все точки на уровне
    for (const auto& row : map) {
        for (char cell : row) {
            if (cell == '.') totalDots++;
        }
    }

    bool isRunning = true;

    while (isRunning) {
        drawMap(map, player, score, totalDots);

        if (score == totalDots) {
            cout << "\nLevel Complete! Press any key to exit...";
            _getch();
            break;
        }

        char key = _getch();
        int dx = 0, dy = 0;

        if (key == 'w' || key == 'W') dy = -1;
        else if (key == 's' || key == 'S') dy = 1;
        else if (key == 'a' || key == 'A') dx = -1;
        else if (key == 'd' || key == 'D') dx = 1;
        else if (key == 'q' || key == 'Q') break;
        else continue; // Игнорируем другие клавиши

        // МЕХАНИКА СКОЛЬЖЕНИЯ: двигаемся, пока впереди не стена
        while (map[player.y + dy][player.x + dx] != '#') {
            player.x += dx;
            player.y += dy;

            // Сбор точек во время скольжения
            if (map[player.y][player.x] == '.') {
                map[player.y][player.x] = ' ';
                score++;
            }

            // [МЕСТО ДЛЯ НОВОВВЕДЕНИЙ]: Проверка на шипы ('^') или монеты ('$')
            // if (map[player.y][player.x] == '^') { ... }

            // Анимация полета (отрисовка каждого шага)
            drawMap(map, player, score, totalDots);
            Sleep(25); // Задержка в миллисекундах для плавности
        }

        // [МЕСТО ДЛЯ НОВОВВЕДЕНИЙ]: Срабатывание батутов или телепортов при остановке
    }

    return 0;
}
