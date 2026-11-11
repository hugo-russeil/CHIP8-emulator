/**
* @file main.c
* @brief Main entry point for the program.
*/

/***********************************************************
*                         Includes                         *
***********************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <termios.h>
#include <unistd.h>

#include "chip.h"
#include "debug.h"
#include "display.h"
#include "input.h"
#include "sound.h"

/***********************************************************
*                           main                           *
***********************************************************/

struct termios original_termios;

static void restore_terminal(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
}

int main (int argc, char **argv) {

    if (argc <= 1) {
        printf("No input file. \n");
        return 0;
    }

    tcgetattr(STDIN_FILENO, &original_termios);
    atexit(restore_terminal);

    initscr();
    noecho();
    curs_set(0);

    if (SDL_Init(SDL_INIT_AUDIO) < 0) return 1;
    if (chip_beep_init() < 0) return 1;
    if (init_display() != 0) return 1;

    init_debug();

    chip8 chip;
    init_chip(&chip);

    load_program(&chip, argv[1]);

    for(;;) {
        run_cycle(&chip);
        draw_display(dsp);
        get_input();

        display_debug(&chip);
        SDL_Delay(16);

        if(quit) break;
    }

    endwin();

    chip_beep_quit();
    close_display();
    return 0;
}
