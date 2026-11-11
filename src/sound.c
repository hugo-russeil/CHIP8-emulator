/**
 * @file sound.c
 * @brief Implements sound handling for the emulator's buzzer.
 */

#include <stdint.h>
#include <SDL2/SDL.h>
#include "sound.h"

#define BEEP_RATE 44100
#define BEEP_HZ   440
#define BEEP_MS   16

static SDL_AudioDeviceID chip_beep_device;

int chip_beep_init(void) {
    SDL_AudioSpec want = {0};

    want.freq = BEEP_RATE;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 1024;

    chip_beep_device = SDL_OpenAudioDevice( NULL, 0, &want, NULL, 0 );

    if (!chip_beep_device) {
        SDL_Log("Audio: %s", SDL_GetError());
        return -1;
    }

    SDL_PauseAudioDevice(chip_beep_device, 0);
    return 0;
}

void chip_beep(void) {
    int16_t samples[BEEP_RATE * BEEP_MS / 1000];

    for (int i = 0; i < BEEP_RATE * BEEP_MS / 1000; ++i) {
        samples[i] = ((i * BEEP_HZ / BEEP_RATE) % 2) ? -8000 : 8000;
    }

    SDL_QueueAudio(chip_beep_device, samples, sizeof(samples));
}

void chip_beep_quit(void) {
    SDL_CloseAudioDevice(chip_beep_device);
}
