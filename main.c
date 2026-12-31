#include<SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include<SDL3/SDL_main.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_scancode.h>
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
    SDL_Event event;
    bool is_running;
}Game;

// Declare first to avoid compiler errors.
bool game_init_sdl(Game *g);
void game_free(Game **game);
bool game_new(Game **game);
void game_events(Game *g);
void game_draw(Game *g);
void game_run(Game *g);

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

    g->renderer=SDL_CreateRenderer(g->window,NULL);

    if (!g->renderer) {
        fprintf(stderr, "Renderer Creation Failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

bool game_new (Game **game) {
    *game = calloc(1, sizeof(Game));

    if (*game == NULL) {
        fprintf(stderr, "game_new failed: %s\n", SDL_GetError());
        return false;
    }

    Game *g = *game;

    if (!game_init_sdl(g)) {
        return false;
    }

    g->is_running=true;

    return true;
}

void game_free(Game **game) {
    if (*game) {
        Game *g = *game;
        if (g->window) {
            SDL_DestroyWindow(g->window);
            g->window=NULL;
        }

        if (g->renderer) {
            SDL_DestroyRenderer(g->renderer);
            g->renderer=NULL;
        }

        free(g);
        g = NULL;
        *game = NULL;

        SDL_Quit();
    }
}

void game_events(Game *g) {
    while (SDL_PollEvent(&g->event)) {
        // Add key inputs in this loop with switch-case structures:
        switch(g->event.type) {
            case SDL_EVENT_QUIT:
                g->is_running=false;
                break;
            case SDL_EVENT_KEY_DOWN:
                switch (g->event.key.scancode) {
                    case SDL_SCANCODE_ESCAPE:
                        g->is_running=false;
                        break;
                    default:
                        break;
                }
            default:
                break;
        }
    }
}

void game_draw(Game *g) {
    SDL_SetRenderDrawColor(g->renderer, 128, 0, 128, 255);

    SDL_RenderClear(g->renderer);
    SDL_RenderPresent(g->renderer);
}

void game_run(Game *g) {
    while (g->is_running) {

        game_events(g);

        game_draw(g);

        SDL_Delay(100);
    }
}

int main(void) {
    bool exit_status = EXIT_FAILURE;

    Game *game = NULL;

    if (game_new(&game)) {
        game_run(game);
        exit_status = EXIT_SUCCESS;
    }

    game_free(&game);

    return exit_status;
}
