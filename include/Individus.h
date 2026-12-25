#pragma once

#include <SDL/SDL.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cstdlib>
#include <math.h>
#include <vector>

#include "Item.h"
#include "PerceptronBrain.h"

using namespace std;

class Individus
{
    public:

        PerceptronBrain brain;

        vector<bool> frontalSensor; // capteur a l'avant: 001000
        vector<double> motors;  // motors[0] moteur droit, motors[1] moteur gauche, vitesse continue

        double x;
        double y;
        double angle;

        int eaten;

        Individus(int nbIn = 6);
        void draw();
        void drawFrontalSensor();

        void avance(double vitesse);
        void tourneDroite(double vitesse);
        void tourneGauche(double vitesse);

        void moove();

        void deplacementMotors();

        void neuronalBrainMoove();

        void updateFrontalSensor(vector<Item> items);

        void eat();

    protected:
    private:

};
