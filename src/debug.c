/**
 * @file debug.c
 * @brief Provides monitoring of the emulator from the terminal.
 */

#include <string.h>
#include <unistd.h>
#include <ncurses.h>
#include "debug.h"

static char frame[80 * 24];
WINDOW *win_reg, *win_st, *win_mem;

void dump(const unsigned char *buf, size_t len, FILE *out) {
    fwrite(buf, 1, len, out);
    fclose(out);
}

void init_debug(void) {
    start_color();
    init_pair(1, COLOR_BLACK, COLOR_WHITE);
    win_reg = newwin(18, 14, 1, 1);
    win_st = newwin(14, 10, 1, 16);
    win_mem = newwin(22, 51, 1, 27);

    
}

void display_debug(chip8 *chip) {
    int row = 0;

    for (uint8_t i = 0x00; i <= 0x0F; i++) {
        mvwprintw(win_reg, i+1, 2, "V%1x: 0x%04x", i, chip->V[i]);
    }
    box(win_reg, 0, 0);
    wrefresh(win_reg);

    for (uint8_t i = 0x00; i < 0x0C; i++) {
        mvwprintw(win_st, i+1, 2, "0x%04x", chip->stack[i]);
    }
    wattron(win_st, COLOR_PAIR(1));
    mvwprintw(win_st, chip->sp+1, 2, "0x%04x", chip->stack[chip->sp]);
    wattroff(win_st, COLOR_PAIR(1));
    box(win_st, 0, 0);
    wrefresh(win_st);

    for (uint16_t i = 0x0200; i < 0x0FF0; i += 0x10) {
        for (uint16_t j = 0x00; j <= 0x0F; j++) {
            mvwprintw(
                win_mem,
                row+1,
                ((j + 1) * 3) - 1, "%02x",
                chip->memory[i+j]
            );
        }
        row++;
    }
    wattron(win_mem, COLOR_PAIR(1));
    mvwprintw(
        win_mem,
        ((chip->pc - 512) / 16) + 1,
        ((((chip->pc - 512) % 16) + 1) * 3) - 1, "%02x",
        chip->memory[chip->pc]
    );
    wattroff(win_mem, COLOR_PAIR(1));
    box(win_mem, 0, 0);
    wrefresh(win_mem);
    
    mvprintw(17, 16, "SP: 0x%02x", chip->sp);
    mvprintw(19, 2, "dt: 0x%04x", chip->dt);
    mvprintw(20, 2, "st: 0x%04x", chip->st);
    mvprintw(21, 2, "I:  0x%04x", chip->I);
    mvprintw(22, 2, "PC: 0x%04x", chip->pc);

    refresh();
}
