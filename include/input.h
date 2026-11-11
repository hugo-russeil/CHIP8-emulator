/**
 * @file input.h
 * @brief
 */

#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>

extern int quit;            /* Has the user asked to quit ? */
extern uint8_t input[16];   /* Hex keyboard */

void get_input(void);

#endif /* INPUT_H */
