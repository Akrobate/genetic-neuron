#pragma once

#include <SDL/SDL.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cstdlib>
#include <math.h>

class Item {
    public:
        double x;
        double y;
        double size;
        Item();
        void draw();
        void positionAleatoire(double xmax,double  ymax,double  xmin);
    protected:
    private:
        double angle;
};