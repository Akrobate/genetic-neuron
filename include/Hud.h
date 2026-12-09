#ifndef HUD_H
#define HUD_H

#include <string>
#include <vector>

void initHud();
void drawHud(int generation, const std::string& name, int speed);
void drawScoreGraph(const std::vector<int>& scores);

#endif
