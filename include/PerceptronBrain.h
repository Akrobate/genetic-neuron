#pragma once

#include <cstdlib>
#include <vector>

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

    protected:
    private:
        int nbIn;
        int nbOut;
};
