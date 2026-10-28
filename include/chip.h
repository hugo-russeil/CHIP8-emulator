/**
 * @file chip.h
 * @brief 
 */

#ifndef CHIP_H
#define CHIP_H

#include <stdint.h>

typedef struct {
    uint8_t memory[4096];   /** 4KiB Memory */
    uint8_t V[16];          /** 16 Registers */

    uint32_t stack[12];     /** 48-bytes Stack */
    uint16_t sp;            /** Stack Pointer */

    uint8_t dt;             /** Delay Timer */
    uint8_t st;             /** Sound Timer */

    uint16_t I;             /** Index Register */
    uint16_t pc;            /** Program Counter */
} chip8;

/**
 * @brief Initialises a Chip-8 object.
 * 
 * @details Initialises and zeroes out the chip's memory, registers, 
 *          counters and timers, then loads the fontset into memory.
 * 
 * @param chip Pointer to the Chip-8 object to initialise.
 */
void init_chip(chip8 *chip);

/**
 * @brief Loads a program into a Chip-8 obejct's memory.
 * 
 * @param chip Ptr to a Chip-8 obj. in the memory of which to load a program.
 * @param path Path to the program to be loaded.
 */
void load_program(chip8 *chip, char *path);

/**
 * @brief Runs a chip8 cycle;
 * 
 * @param chip Pointer to the Chip-8 object to have run a cycle.
 */
void run_cycle(chip8 *chip);

#endif /* CHIP_H  */
