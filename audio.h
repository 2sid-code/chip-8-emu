#ifndef AUDIO_H
#define AUDIO_H
#include "miniaudio.h"
#include <stdatomic.h>
#include <stdbool.h>

typedef struct {
    atomic_bool isActive;
    float phase;
    float freqHz;     // e.g. 440.0f Hz
    float sampleRate; // e.g. 48000.0f
    float volume;     // e.g. 0.15f (square waves are loud)
} Chip8Audio;

bool initChip8Audio(ma_device *device, Chip8Audio *audio);

static void audioCallback(ma_device *device, void *output, const void *input, ma_uint32 frameCount);

#endif // AUDIO_H