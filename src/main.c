/**
* @file main.c
* @brief Main entry point for the program.
*/

/***********************************************************
*                         Includes                         *
***********************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#include "chip.h"
#include "display.h"
#include "input.h"
#include "sound.h"

/***********************************************************
*                           main                           *
***********************************************************/

int main (int argc, char **argv) {

    if (argc <= 1) {
        printf("No input file. \n");
        return 0;
    }

    if (SDL_Init(SDL_INIT_AUDIO) < 0) return 1;
    if (beep_init() < 0) return 1;
    if (init_display() != 0) return 1;

    chip8 chip;
    init_chip(&chip);

    load_program(&chip, argv[1]);

    for(;;) {
        run_cycle(&chip);
        draw_display(dsp);
        get_input();

        SDL_Delay(16);
    }

    beep_quit();
    close_display();
    return 0;
}
