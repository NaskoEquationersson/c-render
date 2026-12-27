#include<SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include<SDL3/SDL_main.h>
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

// Add components when expanding capabilities.
#define SDL_FLAGS SDL_INIT_VIDEO

// Add parameters here.
typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
}Game;

// Declare first to avoid compiler errors.
bool game_init_sdl();
void game_free();

bool game_init_sdl() {
    if (!SDL_Init(SDL_FLAGS)) {
        fprintf(stderr, "SDL Init Failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

void game_free() {
    SDL_Quit();
}

int main(void) {
    bool exit_status = EXIT_FAILURE;

    if (game_init_sdl()) {
        exit_status = EXIT_SUCCESS;
    }

    game_free();

    return exit_status;
}
