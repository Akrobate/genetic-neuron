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
        vector<bool> motors;    // 7 premiers bits moteur droit, 7 derniers moteur gauche ; chaque bit allume ajoute 1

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

        void deplacementAleatoire();

        void neuronalBrainMoove();

        void updateFrontalSensor(vector<Item> items);

        void eat();

    protected:
    private:

};
