#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_NODE_GRAPH
#define MA_NO_ENGINE
#define MA_NO_GENERATION

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <stdatomic.h>
#include <stdbool.h>
#include "audio.h"


void audioCallback(ma_device *device, void *output, const void *input, ma_uint32 frameCount) {
    (void)input;
    Chip8Audio *audio = (Chip8Audio *)device->pUserData;
    float *out = (float *)output;
    bool isActive = atomic_load_explicit(&audio->isActive, memory_order_relaxed);
    float phaseStep = audio->freqHz / audio->sampleRate;

    for (ma_uint32 i = 0; i < frameCount; i++) {
        if (!isActive) {
            out[i] = 0.0f;
            continue;
        }
        out[i] = (audio->phase < 0.5f) ? audio->volume : -audio->volume;
        audio->phase += phaseStep;
        if (audio->phase >= 1.0f) {
            audio->phase -= 1.0f;
        }
    }
}

bool initChip8Audio(ma_device *device, Chip8Audio *audio) {
    atomic_init(&audio->isActive, false);
    audio->phase = 0.0f;
    audio->freqHz = 440.0f;
    audio->sampleRate = 48000.0f;
    audio->volume = 0.15f;

    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = ma_format_f32;
    deviceConfig.playback.channels = 1;
    deviceConfig.sampleRate = (ma_uint32)audio->sampleRate;
    deviceConfig.dataCallback = audioCallback;
    deviceConfig.pUserData = audio;

    if (ma_device_init(NULL, &deviceConfig, device) != MA_SUCCESS) return false;
    if (ma_device_start(device) != MA_SUCCESS) {
        ma_device_uninit(device);
        return false;
    }
    return true;
}