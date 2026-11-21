#include <iostream>
#include <vector>
#include <string>
#include <conio.h>

using namespace std;

int main() {
    vector<string> map = {
        "########",
        "#@     #",
        "#      #",
        "#      #",
        "#      #",
        "########"
    };

    int px = 1, py = 1;

    while (true) {
        system("cls");
        for (int y = 0; y < map.size(); y++) {
            for (int x = 0; x < map[y].size(); x++) {
                if (x == px && y == py) cout << '@';
                else cout << map[y][x];
            }
            cout << endl;
        }

        char key = _getch();
        // БАГ: нет проверки на стены '#' и границы массива!
        if (key == 'w') py--;
        if (key == 's') py++;
        if (key == 'a') px--;
        if (key == 'd') px++;
        if (key == 'q') break;
    }
    return 0;
}
