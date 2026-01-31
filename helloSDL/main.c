#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <stdlib.h>
#include <sdl.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>
#include <SDL_ttf.h>




int main(int argc, char **argv) {
    srand(time(NULL));
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    if (TTF_Init() == -1) {
        fprintf(stderr, "Erreur d'initialisation de TTF_Init : %s\n", TTF_GetError());
        exit(EXIT_FAILURE);
    }

    if (0 != SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init failed: %s", SDL_GetError());
        return EXIT_FAILURE;
    }
    window = SDL_CreateWindow("SDL2", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_SHOWN);
    if (NULL == window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s", SDL_GetError());
        return EXIT_FAILURE;
    }
    renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);
    if (NULL == renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s", SDL_GetError());
        return EXIT_FAILURE;
    }

    gameloop(renderer);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}
