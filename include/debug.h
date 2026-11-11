/**
 * @file debug.h
 * 
 */

#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>
#include "chip.h"

/**
 * @brief Dumps the contents of the provided buffer into the specified output.
 * 
 * @param buf Pointer to the data to be dumped.
 * @param len Length of data to be dumped.
 * @param out Pointer to the output to dump to; may be a file or stdout.
 */
void dump(const unsigned char *buf, size_t len, FILE *out);

/**
 * @brief Prepares the terminal to display debug informations.
 */
void init_debug(void);

/**
 * @brief Writes debug informations to the terminal.
 * @details 
 * 
 * @param chip Pointer the the chip to watch and write debug info for.
 */
void display_debug(chip8 *chip);

#endif /* DEBUG_H */
