//
// Created by marca on 22/01/2026.
//

#ifndef HELLOSDL_FONCT_H
#define HELLOSDL_FONCT_H
#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <stdlib.h>
#include <sdl.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>
#include <SDL_ttf.h>
#define NB_LIGNES_BRIQUES 3
#define NB_COLONNES_BRIQUES 7

struct ball {
    int x;
    int y;
    int h;
    int w;

    int speedX;
    int speedY;

    int r;
    int g;
    int b;
};

struct Brique {
    int x;
    int y;
    int w;
    int h;
    int r;
    int g;
    int b;
    int vivante;
};

struct Brique briques[NB_LIGNES_BRIQUES][NB_COLONNES_BRIQUES];

struct Barre {
    int x;
    int y;
    int w;
    int h;
    int r;
    int g;
    int b;
};

struct vie {
    int x;
    int y;
    int w;
    int h;

    int r;
    int g;
    int b;
};

void DisplayTitle(SDL_Renderer *renderer, char * path) {
    TTF_Font *font = TTF_OpenFont(path, 130);
    SDL_Color color = {255,0,0};
    SDL_Surface* surface = TTF_RenderText_Blended(font, "GameOver ;(",color);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    SDL_Rect dest = {100,100,500,400};
    SDL_RenderCopy(renderer, texture,NULL,&dest);
}
void DisplayWin(SDL_Renderer *renderer, char * path) {
    TTF_Font *font = TTF_OpenFont(path, 130);
    SDL_Color color = {0,255,0};
    SDL_Surface* surface = TTF_RenderText_Blended(font, "YOU WIN ;) ", color);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    SDL_Rect dest = {100,100,500,400};
    SDL_RenderCopy(renderer, texture, NULL, &dest);
}

void spawnBalle(struct ball *c) {
    c->x = 200;
    c->y = 400;
    c->speedX = -2;
    c->speedY = -2;
}

void gameloop(SDL_Renderer *renderer) {
    SDL_bool quit = false;
    SDL_Event event;
    int vie = 3;


    struct vie k = {600,20,20,20,0,255,255};
    struct vie l = {560,20,20,20,0,255,255};
    struct vie m = {520,20,20,20,0,255,255};

    struct ball c;
    spawnBalle(&c);
    c.w = 20;
    c.h = 20;
    c.r = 255;
    c.g = 255;
    c.b = 0;

    struct Barre esp = {280,450,80,10,0,0,255};  // barre propre struct

    bool MoveDroite = false;
    bool MoveGauche  = false;
    bool GameOver = false;
    bool Win = false;


    for (int ligne = 0; ligne < NB_LIGNES_BRIQUES; ligne++) {
        for (int colonne = 0; colonne < NB_COLONNES_BRIQUES; colonne++) {
            briques[ligne][colonne].x = 50 + colonne * 60;
            briques[ligne][colonne].y = 50 + ligne * 30;
            briques[ligne][colonne].w = 50;
            briques[ligne][colonne].h = 20;
            briques[ligne][colonne].r = 150;
            briques[ligne][colonne].g = 0;
            briques[ligne][colonne].b = 0;
            briques[ligne][colonne].vivante = 1;
        }
    }

    int lastTimer = SDL_GetTicks();

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit=true;
                break;
            }
            if (event.type == SDL_KEYUP && event.key.keysym.sym == SDLK_ESCAPE) {
                quit = SDL_TRUE;
                break;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_RIGHT)
                    MoveDroite = true;
                if (event.key.keysym.sym == SDLK_LEFT)
                    MoveGauche = true;
            }

            if (MoveGauche)
                esp.x -= 7;
            if (MoveDroite)
                esp.x += 7;

            if (event.type == SDL_KEYUP) {
                if (event.key.keysym.sym == SDLK_RIGHT)
                    MoveDroite = false;
                if (event.key.keysym.sym == SDLK_LEFT)
                    MoveGauche = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0,0,0,255);
        SDL_RenderClear(renderer);

        if (SDL_GetTicks() - lastTimer > 16) {
            c.x += c.speedX;
            c.y += c.speedY;
            lastTimer = SDL_GetTicks();
        }

        if (c.x + c.w + c.speedX > 640 || c.x + c.speedX < 0) {
            c.speedX *= -1;
        }

        if (c.y + c.speedY < 0) {
            c.speedY *= -1;
        }


        if (esp.x < c.x + c.w && esp.x + esp.w > c.x && esp.y < c.y + c.h && esp.y + esp.h > c.y) {
            c.speedY *= -1;
        }


        for (int ligne = 0; ligne < NB_LIGNES_BRIQUES; ligne++) {
            for (int colonne = 0; colonne < NB_COLONNES_BRIQUES; colonne++) {
                if (briques[ligne][colonne].vivante == 0) continue;

                if (c.x < briques[ligne][colonne].x + briques[ligne][colonne].w &&
                    c.x + c.w > briques[ligne][colonne].x &&
                    c.y < briques[ligne][colonne].y + briques[ligne][colonne].h &&
                    c.y + c.h > briques[ligne][colonne].y) {

                    briques[ligne][colonne].vivante = 0;
                    c.speedY *= -1;
                    goto fin_collision_brique;
                }
            }
        }
        fin_collision_brique:;

        int reste = 0;

        for (int ligne = 0; ligne < NB_LIGNES_BRIQUES; ligne++) {
            for (int colonne = 0; colonne < NB_COLONNES_BRIQUES; colonne++) {
                if (briques[ligne][colonne].vivante) {
                    reste++;
                }
            }
        }

        if (reste == 0) {
            Win = true;
        }


        if (c.y + c.h > 480) {
            vie--;
            spawnBalle(&c);

            if (vie == 2) {
                m.r = 255; m.g = 0; m.b = 0;
            } else if (vie == 1) {
                l.r = 255; l.g = 0; l.b = 0;
            } else if (vie == 0) {
                k.r = 255; k.g = 0; k.b = 0;
            } else if (vie < 0) {
                GameOver = true;
            }
        }

        SDL_Rect rects ={c.x,c.y,c.w,c.h};
        SDL_Rect Vie = {k.x,k.y,k.w,k.h};
        SDL_Rect Vie2 = {l.x,l.y,l.w,l.h};
        SDL_Rect Vie3 = {m.x,m.y,m.w,m.h};
        SDL_Rect Barre = {esp.x,esp.y,esp.w,esp.h};

        for (int ligne = 0; ligne < NB_LIGNES_BRIQUES; ligne++) {
            for (int colonne = 0; colonne < NB_COLONNES_BRIQUES; colonne++) {
                if (briques[ligne][colonne].vivante) {
                    SDL_Rect b = {briques[ligne][colonne].x, briques[ligne][colonne].y, briques[ligne][colonne].w, briques[ligne][colonne].h};
                    SDL_SetRenderDrawColor(renderer, briques[ligne][colonne].r, briques[ligne][colonne].g, briques[ligne][colonne].b, 255);
                    SDL_RenderFillRect(renderer, &b);
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, k.r, k.g, k.b, 255);
        SDL_RenderFillRect(renderer, &Vie);
        SDL_SetRenderDrawColor(renderer, l.r, l.g, l.b, 255);
        SDL_RenderFillRect(renderer, &Vie2);
        SDL_SetRenderDrawColor(renderer, m.r, m.g, m.b, 255);
        SDL_RenderFillRect(renderer, &Vie3);

        SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, 255);
        SDL_RenderFillRect(renderer, &rects);

        SDL_SetRenderDrawColor(renderer, esp.r, esp.g, esp.b,255);
        SDL_RenderFillRect(renderer, &Barre);

        if (GameOver) {
            SDL_RenderClear(renderer);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            DisplayTitle(renderer, "C:\\Users\\marca\\CLionProjects\\helloSDL\\cmake-build-debug\\horrendo.ttf");
        }
        else if (Win) {
            SDL_RenderClear(renderer);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            DisplayWin(renderer, "C:\\Users\\marca\\CLionProjects\\helloSDL\\cmake-build-debug\\horrendo.ttf");
        }

        SDL_RenderPresent(renderer);
    }


}
#endif //HELLOSDL_FONCT_H