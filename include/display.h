/**
 * @file display.h
 * @brief
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#include <SDL2/SDL.h>

#define DISPLAY_WIDTH  64
#define DISPLAY_HEIGHT 32
#define SCALE          10

extern SDL_Window   *window;
extern SDL_Renderer *renderer;

extern uint8_t dsp[64 * 32];   /* 64x32 monochrome display */

int init_display(void);
void draw_display(uint8_t *display);
void close_display(void);

#endif /* DISPLAY_H */
