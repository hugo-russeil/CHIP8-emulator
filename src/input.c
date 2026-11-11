/**
 * @file input.c
 * @brief Implements input handling for the emulator.
 */

#include <SDL2/SDL.h>
#include "input.h"

int quit = 0;
uint8_t input[16] = {0};

void get_input(void) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_KEYDOWN:
                if (event.key.repeat) break;

                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        quit = 1;
                    case SDLK_0: 
                        input[0] = 1;
                    break;

                    case SDLK_1: 
                        input[1] = 1;
                    break;

                    case SDLK_2: 
                        input[2] = 1;
                    break;

                    case SDLK_3: 
                        input[3] = 1;
                    break;

                    case SDLK_4: 
                        input[4] = 1;
                    break;

                    case SDLK_5: 
                        input[5] = 1;
                    break;

                    case SDLK_6: 
                        input[6] = 1;
                    break;

                    case SDLK_7: 
                        input[7] = 1;
                    break;

                    case SDLK_8: 
                        input[8] = 1;
                    break;

                    case SDLK_9: 
                        input[9] = 1;
                    break;

                    case SDLK_a: 
                        input[10] = 1;
                    break;

                    case SDLK_b: 
                        input[11] = 1;
                    break;

                    case SDLK_c: 
                        input[12] = 1;
                    break;

                    case SDLK_d: 
                        input[13] = 1;
                    break;

                    case SDLK_e: 
                        input[14] = 1;
                    break;

                    case SDLK_f: 
                        input[15] = 1;
                    break;

                    default:
                        /* Do nothing. */
                    break;

                }
            break;

            case SDL_KEYUP:
                switch (event.key.keysym.sym) {
                    case SDLK_0: 
                        input[0] = 0;
                    break;

                    case SDLK_1: 
                        input[1] = 0;
                    break;

                    case SDLK_2: 
                        input[2] = 0;
                    break;

                    case SDLK_3: 
                        input[3] = 0;
                    break;

                    case SDLK_4: 
                        input[4] = 0;
                    break;

                    case SDLK_5: 
                        input[5] = 0;
                    break;

                    case SDLK_6: 
                        input[6] = 0;
                    break;

                    case SDLK_7: 
                        input[7] = 0;
                    break;

                    case SDLK_8: 
                        input[8] = 0;
                    break;

                    case SDLK_9: 
                        input[9] = 0;
                    break;

                    case SDLK_a: 
                        input[10] = 0;
                    break;

                    case SDLK_b: 
                        input[11] = 0;
                    break;

                    case SDLK_c: 
                        input[12] = 0;
                    break;

                    case SDLK_d: 
                        input[13] = 0;
                    break;

                    case SDLK_e: 
                        input[14] = 0;
                    break;

                    case SDLK_f: 
                        input[15] = 0;
                    break;

                    default:
                        /* Do nothing. */
                    break;

                }
            break;

            default:
                /* Do nothing. */
            break;
        }
    }
}
