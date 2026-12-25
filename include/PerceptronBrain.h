#pragma once

#include <cstdlib>
#include <math.h>
#include <vector>
#include <iostream>
#include <string>

#include "BinaryConverter.h"

using namespace std;

class PerceptronBrain
{
    public:

        vector<vector <int> > poids;
        vector<bool> in;
        vector<double> out;

        PerceptronBrain(int nbIn = 6);
        void initRandomPoids();
        void think();

        vector<int> exportVectorPoids();
        void importVectorPoids(vector<int> import);

        vector<int> importStringVector(string import, int normValue);
        string exportStringVector(vector<int> vect, int normValue);

        string exportStringBrain(int normValue);
        void importStringBrain(string import, int normValue);

    protected:
    private:
        int nbIn;
        int nbOut;
};
