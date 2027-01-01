#include "../include/Config.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

static string trim(const string& value) {
    size_t start = 0;
    while (start < value.size() && (value[start] == ' ' || value[start] == '\t' || value[start] == '\r'))
        start++;
    size_t end = value.size();
    while (end > start && (value[end - 1] == ' ' || value[end - 1] == '\t' || value[end - 1] == '\r'))
        end--;
    return value.substr(start, end - start);
}

static bool parseInt(const string& value, int& out) {
    if (value.empty())
        return false;
    char* end = NULL;
    long parsed = strtol(value.c_str(), &end, 10);
    if (end == value.c_str() || *end != '\0')
        return false;
    out = (int)parsed;
    return true;
}

static bool parseExecSpeeds(const string& value, vector<int>& speeds) {
    vector<int> parsed;
    stringstream ss(value);
    string part;
    while (getline(ss, part, ',')) {
        int speed = 0;
        if (!parseInt(trim(part), speed) || speed < 1)
            return false;
        parsed.push_back(speed);
    }
    if (parsed.empty())
        return false;
    speeds = parsed;
    return true;
}

static bool parseActivation(const string& value, ActivationFunction& activation) {
    if (value == "SIGMOID" || value == "ACTIVATION_SIGMOID") {
        activation = ACTIVATION_SIGMOID;
        return true;
    }
    if (value == "TANH" || value == "ACTIVATION_TANH") {
        activation = ACTIVATION_TANH;
        return true;
    }
    if (value == "HARD_TANH" || value == "ACTIVATION_HARD_TANH") {
        activation = ACTIVATION_HARD_TANH;
        return true;
    }
    if (value == "RELU" || value == "ACTIVATION_RELU") {
        activation = ACTIVATION_RELU;
        return true;
    }
    return false;
}

bool loadConfig(const string& path, Config& config) {
    if (config.execSpeeds.empty()) {
        config.execSpeeds.push_back(1);
        config.execSpeeds.push_back(2);
        config.execSpeeds.push_back(5);
        config.execSpeeds.push_back(10);
        config.execSpeeds.push_back(100);
        config.execSpeeds.push_back(1000);
    }

    ifstream in(path.c_str());
    if (!in) {
        cerr << "Config introuvable: " << path << ", valeurs par defaut." << endl;
        return false;
    }

    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        lineNo++;
        string trimmed = trim(line);
        if (trimmed.empty() || trimmed[0] == '#')
            continue;

        size_t eq = trimmed.find('=');
        if (eq == string::npos) {
            cerr << "Config ligne " << lineNo << " ignoree: " << trimmed << endl;
            continue;
        }

        string key = trim(trimmed.substr(0, eq));
        string value = trim(trimmed.substr(eq + 1));
        int number = 0;

        if (key == "generationName") {
            if (!value.empty())
                config.generationName = value;
        } else if (key == "nbIndividus") {
            if (parseInt(value, number) && number > 0)
                config.nbIndividus = number;
        } else if (key == "nbItems") {
            if (parseInt(value, number) && number > 0)
                config.nbItems = number;
        } else if (key == "nbSensorInputs") {
            if (parseInt(value, number) && number > 0)
                config.nbSensorInputs = number;
        } else if (key == "generationSeconds") {
            if (parseInt(value, number) && number > 0)
                config.generationSeconds = number;
        } else if (key == "frameMs") {
            if (parseInt(value, number) && number > 0)
                config.frameMs = number;
        } else if (key == "execSpeeds") {
            parseExecSpeeds(value, config.execSpeeds);
        } else if (key == "activationFunction") {
            parseActivation(value, config.activationFunction);
        } else if (key == "initialWindowW") {
            if (parseInt(value, number) && number > 0)
                config.initialWindowW = number;
        } else if (key == "initialWindowH") {
            if (parseInt(value, number) && number > 0)
                config.initialWindowH = number;
        } else if (key == "minWindowW") {
            if (parseInt(value, number) && number > 0)
                config.minWindowW = number;
        } else if (key == "minWindowH") {
            if (parseInt(value, number) && number > 0)
                config.minWindowH = number;
        } else {
            cerr << "Config cle inconnue ligne " << lineNo << ": " << key << endl;
        }
    }

    if (config.initialWindowW < config.minWindowW)
        config.initialWindowW = config.minWindowW;
    if (config.initialWindowH < config.minWindowH)
        config.initialWindowH = config.minWindowH;

    return true;
}
