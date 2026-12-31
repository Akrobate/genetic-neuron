#include <SDL/SDL.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cstdlib>
#include <stdio.h>
#include <vector>

#include <iostream>
#include <numbers>
#include <string>
#include <sstream>
#include <fstream>

#include "include/Monde.h"
#include "include/Evolution.h"
#include "include/Individus.h"
#include "include/Item.h"

#include "include/Hud.h"

using namespace std;

void Dessiner();
void initGL();
void applyWindowSize(int width, int height);

const int initialWindowW = 800;
const int initialWindowH = 600;
const int minWindowW = 320;
const int minWindowH = 240;
int windowW = initialWindowW;
int windowH = initialWindowH;

Monde myMonde;

const string generationName = "test3";
const int nbIndividus = 100;
const int nbItems = 20;
const int nbSensorInputs = 12;
const int generationSeconds = 60;
const int frameMs = 10;
const int execSpeeds[] = {1, 2, 5, 10, 100, 1000};
const int execSpeedCount = 6;

// ACTIVATION_SIGMOID, ACTIVATION_TANH, ACTIVATION_HARD_TANH, ACTIVATION_RELU
const ActivationFunction activationFunction = ACTIVATION_TANH;

bool play = true;
int camMode = 0;
int speedIndex = 0;
int execSpeed = execSpeeds[0];
bool showScores = false;
vector<int> generationScores;


static void loadScores(vector<int>& scores) {
    for (int n = 1; ; n++) {
        ostringstream path;
        path << "data/" << generationName << "-" << n << ".txt";
        ifstream in(path.str().c_str());
        if (!in)
            break;
        string key;
        while (in >> key) {
            if (key == "SCORETOTAL:") {
                int value = 0;
                in >> value;
                scores.push_back(value);
                break;
            }
        }
    }
}


static void setExecSpeed(int next) {
    if (next < 0 || next >= execSpeedCount) return;
    speedIndex = next;
    execSpeed = execSpeeds[speedIndex];
}


int main(int argc, char *argv[]) {

    SDL_Event event;
    initGL();
    Uint32 last_time = SDL_GetTicks();
    Uint32 current_time,ellapsed_time;
    Uint32 start_time;
    int stepsPerGeneration = generationSeconds * 1000 / frameMs;
    int generationSteps = 0;

    PerceptronBrain::setActivation(activationFunction);
    myMonde.setSensorInputs(nbSensorInputs);

    if (!myMonde.loadLastGeneration(generationName)) {
        myMonde.createIndividus(nbIndividus);
        myMonde.createItems(nbItems);
    }

    printf("GENERATion:%d", myMonde.generation);
    loadScores(generationScores);

    while(1) {

        start_time = SDL_GetTicks();
        while (SDL_PollEvent(&event)) {
            switch(event.type) {
                case SDL_KEYDOWN:
                   switch(event.key.keysym.sym){
                        case SDLK_LEFT:
                            setExecSpeed(speedIndex - 1);
                        break;
                        case SDLK_RIGHT:
                            setExecSpeed(speedIndex + 1);
                        break;
                        case SDLK_UP:
                            if (camMode < 4) {
                                camMode++;
                            } else {
                                camMode = 0;
                            }
                        break;
                        case SDLK_p:
                            play = !play;
                        break;
                        case SDLK_ESCAPE:
                            exit(0);
                        break;
                        case SDLK_g:
                            showScores = !showScores;
                        break;
                    }

                break;
                case SDL_KEYUP:
                break;
                case SDL_QUIT:
                    exit(0);
                break;
                case SDL_VIDEORESIZE:
                    applyWindowSize(event.resize.w, event.resize.h);
                break;
                }
            }

        current_time = SDL_GetTicks();
        ellapsed_time = current_time - last_time;
        last_time = current_time;

        if (play) {
            for (int s = 0; s < execSpeed; s++) {
                myMonde.step();
                generationSteps++;
                if (generationSteps < stepsPerGeneration)
                    continue;

                generationSteps = 0;
                myMonde.generation++;
                int scoreTotal = 0;
                for (int i = 0; i < myMonde.individus.size(); i++) {
                    scoreTotal += myMonde.individus[i].eaten;
                }
                cout << "SCORETOTAL: " << scoreTotal << endl;
                generationScores.push_back(scoreTotal);
                ostringstream oss;
                oss << myMonde.generation;
                myMonde.saveIndividus(generationName + "-" + oss.str() + ".txt");

                Evolution myEvolution;
                myEvolution.setIndividus(myMonde.individus);
                myEvolution.createNewGeneration();
                myMonde.individus.clear();

                printf("%zu Taille de nouveau generation individus\n" , myEvolution.newGenerationIndividus.size());
                myMonde.individus = myEvolution.newGenerationIndividus;
                myMonde.clearEat();
                printf("------\n");
            }
        }
        Dessiner();
        ellapsed_time = SDL_GetTicks() - start_time;
        if (ellapsed_time < frameMs)
        {
            SDL_Delay(frameMs - ellapsed_time);

        }
    }
    return 0;
}


void Dessiner() {

    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    double lang;
    double lx ;
    double ly;

    switch(camMode) {
        case 0:
            gluLookAt(200,200,200, 0,0,0, 0,0,1);
        break;
        case 1:
            gluLookAt(1,1,900, 0,0,0, 0,0,1);
        break;
        case 2:
            gluLookAt(100,100,100, 0,0,0, 0,0,1);
        break;
        case 3:
            lang = myMonde.individus[0].angle;
            lx = myMonde.individus[0].x;
            ly = myMonde.individus[0].y;
            gluLookAt(lx,ly,100, 0,0,0, 0,0,1);
        break;
        case 4:
            lang = myMonde.individus[0].angle;
            lx = myMonde.individus[0].x;
            ly = myMonde.individus[0].y;
            gluLookAt(lx,ly,100, lx + 20 * cos(lang / 180 * std::numbers::pi), ly + 20 *  sin(lang / 180 * std::numbers::pi), 1 , 0,0,1);
        break;

    }

    myMonde.draw();
    drawHud(myMonde.generation, generationName, execSpeed);
    if (showScores)
        drawScoreGraph(generationScores);

    glFlush();
    SDL_GL_SwapBuffers();
}


void applyWindowSize(int width, int height) {
    if (width < minWindowW)
        width = minWindowW;
    if (height < minWindowH)
        height = minWindowH;

    windowW = width;
    windowH = height;
    SDL_SetVideoMode(windowW, windowH, 32, SDL_OPENGL | SDL_RESIZABLE);

    glViewport(0, 0, windowW, windowH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(70, (double)windowW / (double)windowH, 1, 1000);
    glEnable(GL_DEPTH_TEST);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glFrontFace(GL_CW);
    glShadeModel(GL_SMOOTH);
    setHudWindowSize(windowW, windowH);
}


void initGL() {

    SDL_Init(SDL_INIT_VIDEO);
    atexit(SDL_Quit);
    SDL_WM_SetCaption("Genetic neuron", NULL);
    applyWindowSize(initialWindowW, initialWindowH);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    initHud();
}
