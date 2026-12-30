#pragma once

#include <string>
#include <vector>

void initHud();
void setHudWindowSize(int width, int height);
void drawHud(int generation, const std::string& name, int speed);
void drawScoreGraph(const std::vector<int>& scores);
