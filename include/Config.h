#pragma once

#include <string>
#include <vector>

#include "PerceptronBrain.h"

using namespace std;

struct Config {
    string generationName = "test3";
    int nbIndividus = 100;
    int nbItems = 20;
    int nbSensorInputs = 12;
    int generationSeconds = 60;
    int frameMs = 10;
    vector<int> execSpeeds;
    ActivationFunction activationFunction = ACTIVATION_TANH;
    int initialWindowW = 800;
    int initialWindowH = 600;
    int minWindowW = 320;
    int minWindowH = 240;
};

bool loadConfig(const string& path, Config& config);
