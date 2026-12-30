#include "../include/Hud.h"

#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <stdio.h>
#include <vector>

using namespace std;

static TTF_Font* hudFont = NULL;
static int hudWindowW = 800;
static int hudWindowH = 600;

static int drawHudLine(const char* text, int x, int y) {
    SDL_Color white = {255, 255, 255, 0};
    SDL_Surface* src = TTF_RenderUTF8_Blended(hudFont, text, white);
    if (!src) return 0;

    vector<unsigned char> rgba(src->w * src->h * 4);
    SDL_LockSurface(src);
    for (int row = 0; row < src->h; row++) {
        Uint32* pixels = (Uint32*)((Uint8*)src->pixels + row * src->pitch);
        for (int col = 0; col < src->w; col++) {
            Uint8 r, g, b, a;
            SDL_GetRGBA(pixels[col], src->format, &r, &g, &b, &a);
            int i = (row * src->w + col) * 4;
            rgba[i] = r;
            rgba[i + 1] = g;
            rgba[i + 2] = b;
            rgba[i + 3] = a;
        }
    }
    SDL_UnlockSurface(src);

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    // shortcut: NPOT texture, pad to a power of two if the HUD is blank on an old GPU
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, src->w, src->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, &rgba[0]);

    int w = src->w;
    int h = src->h;
    SDL_FreeSurface(src);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2i(x, y);
    glTexCoord2f(1, 0); glVertex2i(x + w, y);
    glTexCoord2f(1, 1); glVertex2i(x + w, y + h);
    glTexCoord2f(0, 1); glVertex2i(x, y + h);
    glEnd();
    glDeleteTextures(1, &tex);
    return h;
}

void setHudWindowSize(int width, int height) {
    hudWindowW = width > 0 ? width : 1;
    hudWindowH = height > 0 ? height : 1;
}

void initHud() {
    if (TTF_Init() < 0) {
        printf("TTF_Init: %s\n", TTF_GetError());
        return;
    }
    hudFont = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 18);
    if (!hudFont)
        printf("TTF_OpenFont: %s\n", TTF_GetError());
}

void drawHud(int generation, const string& name, int speed) {
    if (!hudFont) return;

    char generationLine[64];
    char nameLine[128];
    char speedLine[32];
    snprintf(generationLine, sizeof generationLine, "Generation: %d", generation);
    snprintf(nameLine, sizeof nameLine, "Nom: %s", name.c_str());
    snprintf(speedLine, sizeof speedLine, "Vitesse: x%d", speed);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, hudWindowW, hudWindowH, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glColor3f(1, 1, 1);

    int y = 8;
    const char* lines[3] = {generationLine, nameLine, speedLine};
    for (int i = 0; i < 3; i++) {
        int h = drawHudLine(lines[i], 8, y);
        y += (h ? h : 18) + 4;
    }

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void drawScoreGraph(const vector<int>& scores) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, hudWindowW, hudWindowH, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    int margin = 24;
    int panelLeft = margin;
    int panelRight = hudWindowW - margin;
    int panelTop = margin;
    int panelBottom = hudWindowH - margin;
    if (panelRight <= panelLeft + 40) {
        panelLeft = 4;
        panelRight = hudWindowW - 4;
    }
    if (panelBottom <= panelTop + 40) {
        panelTop = 4;
        panelBottom = hudWindowH - 4;
    }

    glColor4f(0.05f, 0.05f, 0.08f, 0.92f);
    glBegin(GL_QUADS);
    glVertex2i(panelLeft, panelTop);
    glVertex2i(panelRight, panelTop);
    glVertex2i(panelRight, panelBottom);
    glVertex2i(panelLeft, panelBottom);
    glEnd();

    int left = panelLeft + 40;
    int right = panelRight - 24;
    int top = panelTop + 40;
    int bottom = panelBottom - 76;
    if (right <= left)
        right = left + 1;
    if (bottom <= top)
        bottom = top + 1;
    glColor3f(0.45f, 0.45f, 0.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2i(left, top);
    glVertex2i(right, top);
    glVertex2i(right, bottom);
    glVertex2i(left, bottom);
    glEnd();

    int maxScore = 1;
    for (size_t i = 0; i < scores.size(); i++) {
        if (scores[i] > maxScore)
            maxScore = scores[i];
    }

    if (!scores.empty()) {
        glColor3f(0.35f, 0.9f, 0.45f);
        glBegin(GL_LINE_STRIP);
        for (size_t i = 0; i < scores.size(); i++) {
            float x = left;
            if (scores.size() > 1)
                x = left + (right - left) * (float)i / (float)(scores.size() - 1);
            float y = bottom - (bottom - top) * (float)scores[i] / (float)maxScore;
            glVertex2f(x, y);
        }
        glEnd();
    }

    if (hudFont) {
        glEnable(GL_TEXTURE_2D);
        glColor3f(1, 1, 1);
        drawHudLine("Scores des generations", panelLeft + 8, panelTop + 4);
        char info[96];
        if (scores.empty())
            snprintf(info, sizeof info, "Aucun score");
        else
            snprintf(info, sizeof info, "Dernier: %d   Max: %d   n=%zu", scores.back(), maxScore, scores.size());
        drawHudLine(info, panelLeft + 8, panelBottom - 60);
        glDisable(GL_TEXTURE_2D);
    }

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}
