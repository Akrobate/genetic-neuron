#pragma once

#include <string>
#include <vector>

void initHud();
void drawHud(int generation, const std::string& name, int speed);
void drawScoreGraph(const std::vector<int>& scores);
