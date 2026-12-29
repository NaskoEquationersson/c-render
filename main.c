#include<SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include<SDL3/SDL_main.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

// Add components when expanding capabilities.
#define SDL_FLAGS SDL_INIT_VIDEO

// Preference
#define WINDOW_TITLE "Open Window"
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Add parameters here.
typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
}Game;

// Declare first to avoid compiler errors.
bool game_init_sdl(Game *g);
void game_free(Game *g);

bool game_init_sdl(Game *g) {
    if (!SDL_Init(SDL_FLAGS)) {
        fprintf(stderr, "SDL Init Failed: %s\n", SDL_GetError());
        return false;
    }

    g->window=SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);

    if (!g->window) {
        fprintf(stderr, "Window Creation Failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

void game_free(Game *g) {
    if (g->window) {
        SDL_DestroyWindow(g->window);
        g->window=NULL;
    }
    SDL_Quit();
}

int main(void) {
    bool exit_status = EXIT_FAILURE;

    Game game = {0};

    if (game_init_sdl(&game)) {
        exit_status = EXIT_SUCCESS;
    }

    SDL_Delay(5000);

    game_free(&game);

    return exit_status;
}
