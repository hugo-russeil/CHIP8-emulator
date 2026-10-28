/**
 * @file display.c
 * @brief Implements window handling and displaying functions.
 */

#include <stdint.h>
#include <stdbool.h>

#include "display.h"

SDL_Window   *window;
SDL_Renderer *renderer;

uint8_t dsp[64 * 32] = {0};

int init_display(void) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return -1;

    window = SDL_CreateWindow(
        "Chip-8",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        DISPLAY_WIDTH * SCALE,
        DISPLAY_HEIGHT * SCALE,
        SDL_WINDOW_SHOWN
    );

    if (!window) return -1;

    renderer = SDL_CreateRenderer( window, -1, SDL_RENDERER_ACCELERATED );

    if (!renderer) return -1;
    return 0;
}

void draw_display(uint8_t *display) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++) {
        if (!display[i]) continue;

        SDL_Rect pixel = {
            (i % DISPLAY_WIDTH) * SCALE,
            (i / DISPLAY_WIDTH) * SCALE,
            SCALE,
            SCALE
        };

        SDL_RenderFillRect(renderer, &pixel);
    }

    SDL_RenderPresent(renderer);
}

void close_display(void) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
