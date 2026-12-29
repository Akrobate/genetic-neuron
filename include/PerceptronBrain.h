#pragma once

#include <cstdlib>
#include <vector>

using namespace std;

enum ActivationFunction {
    ACTIVATION_SIGMOID,
    ACTIVATION_TANH,
    ACTIVATION_HARD_TANH,
    ACTIVATION_RELU
};

class PerceptronBrain
{
    public:

        vector<vector <int> > poids;
        vector<bool> in;
        vector<double> out;

        PerceptronBrain(int nbIn = 6);
        void initRandomPoids();
        void think();
        static void setActivation(ActivationFunction activation);

        vector<int> exportVectorPoids();
        void importVectorPoids(vector<int> import);

    protected:
    private:
        int nbIn;
        int nbOut;
};
