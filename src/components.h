#ifndef COMPONENTS_H
#define COMPONENTS_H
#include "audio.h"
#include "display.h"
#include <stdint.h>
#include <stdatomic.h>

#include "stack.h"
#include "keyboard.h" 

#define HOLDMS 50

typedef _Atomic(uint8_t) atomic_uint8_t;
typedef struct {

    uint8_t memory[4096];
    uint8_t regfile[16];
    uint16_t regI;
    atomic_uint8_t regDelay;
    atomic_uint8_t regSound;
    uint16_t pc;
    Stack stack;
    display display;
    void *keyboard;
    Chip8Audio audio;
    ma_device audioDevice;
} machine;

int initializeMachine(machine *target, char *path);
int reloadMachine(machine *target, char *path);
#endif //COMPONENTS_H
