#include "../include/PerceptronBrain.h"

#include <cmath>

static ActivationFunction currentActivation = ACTIVATION_SIGMOID;

void PerceptronBrain::setActivation(ActivationFunction activation) {
    currentActivation = activation;
}

PerceptronBrain::PerceptronBrain(int nbIn) {
    // Last input is the bias: always 1, its weight is learned like the others.
    this->in.assign(nbIn + 1, 0);
    this->in[nbIn] = 1;
    this->out.assign(2, 0);

    vector<int> _tmp;
    this->nbIn = this->in.size();
    this->nbOut = this->out.size();

    _tmp.assign(this->nbIn,0);
    this->poids.assign(this->nbOut, _tmp);
}


void PerceptronBrain::initRandomPoids() {
    for (int i=0; i < nbOut; i++) {
        for (int j=0; j < nbIn; j++) {
            this->poids[i][j] = ((rand()%256) - 128);
        }
    }
}


void PerceptronBrain::think() {

    const double motorMaxSpeed = 7.0;
    const double motorScale = 64.0;
    double total = 0;
    this->in[nbIn - 1] = 1;

    for (int i = 0; i < nbOut; i++) {
        for (int j = 0; j < nbIn; j++) {
            if (this->in[j]) {
                total += this->poids[i][j];
            }
        }
        if (currentActivation == ACTIVATION_TANH) {
            this->out[i] = motorMaxSpeed * tanh(total / motorScale);
        } else if (currentActivation == ACTIVATION_HARD_TANH) {
            double speed = motorMaxSpeed * (total / motorScale);
            if (speed > motorMaxSpeed)
                speed = motorMaxSpeed;
            else if (speed < -motorMaxSpeed)
                speed = -motorMaxSpeed;
            this->out[i] = speed;
        } else if (currentActivation == ACTIVATION_RELU) {
            double speed = motorMaxSpeed * (total / motorScale);
            if (speed < 0.0)
                speed = 0.0;
            else if (speed > motorMaxSpeed)
                speed = motorMaxSpeed;
            this->out[i] = speed;
        } else {
            this->out[i] = motorMaxSpeed / (1.0 + exp(-total / motorScale));
        }
        total = 0;
    }
}


vector<int> PerceptronBrain::exportVectorPoids() {
    int inSize = this->in.size();
    int outSize = this->out.size();

    vector<int> result;
    for (int i = 0; i < outSize; i++) {
        for (int j = 0; j < inSize; j++) {
            result.push_back(this->poids[i][j]);
        }
    }
    return result;
}


void PerceptronBrain::importVectorPoids(vector<int> import) {
    int inSize = this->in.size();
    int outSize = this->out.size();

    if ((int)import.size() != inSize * outSize)
        return;

    int x = 0;
    for (int i = 0; i < outSize; i++) {
        for (int j = 0; j < inSize; j++) {
            this->poids[i][j] = import[x];
            x++;
        }
    }
}

