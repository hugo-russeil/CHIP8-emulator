/**
 * @file chip.c
 * @brief
 */

/***********************************************************
*                         Includes                         *
***********************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chip.h"
#include "display.h"
#include "fontset.h"
#include "input.h"
#include "sound.h"

/***********************************************************
*                    Helper definitions                    *
***********************************************************/

static void dump(const unsigned char *buf, size_t len, FILE *out) {
    fwrite(buf, 1, len, out);
    fclose(out);
}

static void bail(chip8 *chip, uint16_t opcode) {
    printf("Error encountered at address 0x%04x:\n", chip->pc);
    printf("Unknown instruction: 0x%04x.\n", opcode);
    FILE *out = fopen("output.bin", "wb");
    dump(chip->memory, 4096, out);
    printf("Memory dumped.\n");
    exit(0);
}

/***********************************************************
*                   Function definitions                   *
***********************************************************/

void init_chip(chip8 *chip) {
    
    memset(chip->memory, 0, 4096);
    memset(chip->V, 0, 16);

    memset(chip->stack, 0, 48);
    chip->sp = 0;

    chip->dt = 0;
    chip->st = 0;
    
    chip->I = 0;
    chip->pc = 0x200;   /* PC starts at addr 0x200; After fontset. */

    for(int i = 0; i < 80; ++i) {
        chip->memory[i] = fontset[i];
    }

    return;
}

void load_program(chip8 *chip, char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    for (int i = 0; i < size; i++) {
        chip->memory[i + 512] = (uint8_t)fgetc(fp);
    }
}

void run_cycle(chip8 *chip) {

    uint16_t x, y, n;
    uint8_t pc_flag = 0x01; /* To hold back PC when needed. */

    /* Fetch opcode */
    uint16_t opcode = chip->memory[chip->pc] << 8 | chip->memory[chip->pc + 1];

    /* Decode and execute opcode */
    switch(opcode & 0xF000) {
        case 0x0000:
            switch(opcode & 0x000F) {
                case 0x0000:    /* 00E0: Clears the screen. */
                    memset(dsp, 0, 2048);
                break;
        
                case 0x000E:    /* 00EE: Returns from a subroutine. */
                    chip->sp--;
                    chip->pc = (uint16_t)chip->stack[chip->sp];
                break;

                default:
                    bail(chip, opcode);
                break;
            }
        break;

        case 0x1000:            /* 1NNN: Jumps to address NNN. */
            chip->pc = opcode & 0x0FFF;
            pc_flag ^= 1;
        break;

        case 0x2000:            /* 2NNN: Calls subroutine at NNN. */
            chip->stack[chip->sp] = chip->pc;
            chip->sp++;
            chip->pc = opcode & 0x0FFF;
            pc_flag ^= 1;
        break;

        case 0x3000:            /* 3XNN: Skips next instruction if VX == NN. */
            x = (opcode & 0x0F00) >> 8;
            n = opcode & 0x00FF;
            if(chip->V[x] == n) chip->pc += 2;
        break;

        case 0x4000:            /* 4XNN: Skips next instruction if VX != NN. */
            x = (opcode & 0x0F00) >> 8;
            n = opcode & 0x00FF;
            if(chip->V[x] != n) chip->pc += 2;
        break;

        case 0x5000:            /* 5XY0: Skips next instruction if VX == VY. */
            x = (opcode & 0x0F00) >> 8;
            y = (opcode & 0x00F0) >> 4;
            if(chip->V[x] == chip->V[y]) chip->pc += 2;
        break;

        case 0x6000:            /* 6XNN: Sets VX to NN. */
            x = (opcode & 0x0F00) >> 8;
            n = opcode & 0x00FF;
            chip->V[x] = (uint8_t)n;
        break;

        case 0x7000:            /* 7XNN: Adds NN to VX. */
            x = (opcode & 0x0F00) >> 8;
            n = opcode & 0x00FF;
            chip->V[x] += (uint8_t)n;
        break;

        case 0x8000:
            switch(opcode & 0x000F) {
                case 0x0000:    /* 8XY0: Sets VX to the value of VY. */
                    x = (opcode & 0x0F00) >> 8;
                    y = (opcode & 0x00F0) >> 4;
                    chip->V[x] = chip->V[y];
                break;

                case 0x0001:    /* 8XY1: Sets VX to VX | VY. */
                    x = (opcode & 0x0F00) >> 8;
                    y = (opcode & 0x00F0) >> 4;
                    chip->V[x] |= chip->V[y];
                break;

                case 0x0002:    /* 8XY2: Sets VX to VX & VY. */
                    x = (opcode & 0x0F00) >> 8;
                    y = (opcode & 0x00F0) >> 4;
                    chip->V[x] &= chip->V[y];
                break;

                case 0x0003:    /* 8XY3: Sets VX to VX ^ VY. */
                    x = (opcode & 0x0F00) >> 8;
                    y = (opcode & 0x00F0) >> 4;
                    chip->V[x] ^= chip->V[y];
                break;

                case 0x0004:    /* 8XY4: Adds VY to VX. */
                    x = (opcode & 0x0F00) >> 8;
                    y = (opcode & 0x00F0) >> 4;

                    uint16_t tmp = chip->V[x] += chip->V[y];
                    chip->V[x] = (uint8_t)(tmp & 0x00FF);

                    if((tmp & 0xFF00)) chip->V[0x0F] = 0x01;
                    else chip->V[0x0F] = 0x00;
                    
                break;

                case 0x0005:    /* 8XY5: Subs VY from VX. */
                    x = (opcode & 0x0F00) >> 8;
                    y = (opcode & 0x00F0) >> 4;

                    if(chip->V[x] > chip->V[y]) chip->V[0x0F] = 0x01;
                    else chip->V[0x0F] = 0x00;
                    chip->V[x] -= chip->V[y];
                break;

                case 0x0006:    /* 8XY6: Shifts VX to the right by 1. */
                    x = (opcode & 0x0F00) >> 8;
                    chip->V[0xF] = chip->V[x] & 0x01;
                    chip->V[x] = chip->V[x] >> 1;
                break;

                case 0x0007:    /* 8XY7: Sets VX to VY minus VX. */
                    x = (opcode & 0x0F00) >> 8;
                    y = (opcode & 0x00F0) >> 4;

                    if(chip->V[x] < chip->V[y]) chip->V[0x0F] = 0x01;
                    else chip->V[0x0F] = 0x00;
                    chip->V[x] = chip->V[y] - chip->V[x];
                break;

                case 0x000E:    /* 8XYE: Shifts VX to the left by 1. */
                    x = (opcode & 0x0F00) >> 8;
                    chip->V[0xF] = chip->V[x] & 0x80;
                    chip->V[x] = chip->V[x] << 1;
                break;

                default:
                    bail(chip, opcode);
                break;
            }
        break;

        case 0x9000:            /* 9XY0: Skips next instruction if VX != VY. */
            x = (opcode & 0x0F00) >> 8;
            y = (opcode & 0x00F0) >> 4;
            if(chip->V[x] != chip->V[y]) chip->pc += 2;
        break;

        case 0xA000:            /* ANNN: Sets I to the address NNN. */
            chip->I = opcode & 0x0FFF;
        break;

        case 0xB000:            /* BNNN: Jumps to the address NNN plus V0. */
            chip->pc = (opcode & 0x0FFF) + chip->V[0];
            pc_flag ^= 1;
        break;

        case 0xC000:            /* CXNN: Sets VX to rand % 256 & NN. */
            x = (opcode & 0x0F00) >> 8;
            n = opcode & 0x00FF;
            chip->V[x] = (uint8_t)((rand() % 256) & n);
        break;

        case 0xD000:            /* DXYN: Draws 8xN sprite at VX, VY from I. */
            x = (opcode & 0x0F00) >> 8;
            y = (opcode & 0x00F0) >> 4;
            n = (opcode & 0x000F);

            chip->V[0x0F] = 0x00;

            uint16_t pos = (uint16_t)(chip->V[y] << 6) + chip->V[x];

            for(uint16_t i = 0; i < n; i++) {
                if((chip->V[y] + i) > 32) break;
                uint8_t temp[8];
                for(uint8_t j = 0x00; j < 0x08; j++) {
                    if((pos + (i << 6) + i) > 2048) continue;
                    temp[i] = dsp[pos + (i << 6) + i];
                }

                uint8_t ln = chip->memory[chip->I + i];
                dsp[pos + (i << 6)]     ^= ln & 0x80;
                dsp[pos + (i << 6) + 1] ^= ln & 0x40;
                dsp[pos + (i << 6) + 2] ^= ln & 0x20;
                dsp[pos + (i << 6) + 3] ^= ln & 0x10;
                dsp[pos + (i << 6) + 4] ^= ln & 0x08;
                dsp[pos + (i << 6) + 5] ^= ln & 0x04;
                dsp[pos + (i << 6) + 6] ^= ln & 0x02;
                dsp[pos + (i << 6) + 7] ^= ln & 0x01;

                for(uint8_t j = 0x00; j < 0x08; j++) {
                    if(temp[i] > dsp[pos + (i << 6) + i]) chip->V[0x0F] = 0x01;
                }
            }
        break;

        case 0xE000:
            switch(opcode & 0x000F) {
                case 0x000E:    /* EX9E: Skips next instruction if key[VX].*/
                    x = (opcode & 0x0F00) >> 8;
                    if(input[chip->V[x]]) chip->pc += 2;
                break;

                case 0x0001:    /* EXA1: Skips next instruction if ! key[VX].*/
                    x = (opcode & 0x0F00) >> 8;
                    if(!input[chip->V[x]]) chip->pc += 2;
                break;

                default:
                    bail(chip, opcode);
                break;
            }
        break;

        case 0xF000:
            switch(opcode & 0x00FF) {
                case 0x0007:    /* FX07: Sets VX to the value of dt. */
                    x = (opcode & 0x0F00) >> 8;
                    chip->V[x] = chip->dt;
                break;

                case 0x000A:    /* FX0A: Waits for a key press, store to VX. */
                    x = (opcode & 0x0F00) >> 8;
                    pc_flag ^= 1;
                    for(uint8_t i = 0x00; i <= 0x0F; i++) {
                        if(input[i]) {
                            chip->V[x] = i;
                            pc_flag ^= 1;
                        }
                    }
                break;

                case 0x0015:    /* FX15: Sets dt to VX. */
                    x = (opcode & 0x0F00) >> 8;
                    chip->dt = chip->V[x];
                break;

                case 0x0018:    /* FX18: Sets st to VX. */
                    x = (opcode & 0x0F00) >> 8;
                    chip->st = chip->V[x];
                break;

                case 0x001E:    /* FX1E: Adds VX to I. */
                    x = (opcode & 0x0F00) >> 8;
                    chip->I += chip->V[x];
                break;

                case 0x0029:    /* FX29: Sets I addr of sprite for ch at VX. */
                    x = (opcode & 0x0F00) >> 8;
                    uint8_t ch = chip->V[x];
                    chip->I = 0x00 + (5 * ch);
                break;

                case 0x0033:    /* FX33: Stores the BCD rep. of VX at I. */
                    x = (opcode & 0x0F00) >> 8;
                    uint8_t val = chip->V[x];
                    chip->memory[chip->I] = (uint8_t)(val / 100);
                    chip->memory[chip->I + 1] = (uint8_t)((val % 100) / 10);
                    chip->memory[chip->I + 2] = (uint8_t)(val % 10);
                break;

                case 0x0055:    /* FX55: Dumps registers 0-X to memory at I. */
                    x = (opcode & 0x0F00) >> 8;
                    for(uint16_t i = 0; i <= x; i++) {
                        chip->memory[chip->I + i] = chip->V[i];
                    }
                break;

                case 0x0065:    /* FX65: Loads registers form memory at I. */
                    x = (opcode & 0x0F00) >> 8;
                    for(uint16_t i = 0; i < x; i++) {
                        chip->V[i] = chip->memory[chip->I + i];
                    }
                break;

                default:
                    bail(chip, opcode);
                break;
            }
        break;

        default:                /* Unknown opcode encountered: bail. */
            bail(chip, opcode);
        break;
    }

    /* Update timers */
    if(chip->dt > 0) chip->dt--;

    if(chip->st > 0) {
        beep();
        chip->st--;
    }

    if(pc_flag) chip->pc += 2;
    else pc_flag = 1;

    return;
}
