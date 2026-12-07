#pragma once
#include <vector>
#include <string>
#include "terminal.h"

enum InputAction { NONE, MOVE, RESTART, QUIT };

InputAction parseInput(int key, int &dx, int &dy);
void slidePlayer(std::vector<std::string> &map, Point &player, int dx, int dy,
                 int &dotsCollected, int totalDots, int totalBonusScore,
                 int &levelBonus, int levelNum, bool &isDead);
