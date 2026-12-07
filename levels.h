#pragma once
#include <vector>
#include <string>
#include "terminal.h"

std::vector<std::vector<std::string>> getLevels();
bool isValid(const std::vector<std::string> &map, int x, int y);
Point findOtherTeleport(const std::vector<std::string> &map, Point current);
