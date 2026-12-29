#include "components.h"
#include <stdio.h>
#include "stack.h"
#include <string.h>
#include "timers.h"
#include "display.h"

static int loadFont(machine *target) {
    uint8_t font[] = {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };
    memcpy(target->memory, (void *)font, sizeof(font));
    return 0;
}

static int loadRom(machine *target, char *path) {
    uint8_t rom[4096 - 512] = {0};
    FILE *romFile = fopen(path, "rb");
    if (!romFile) {
        perror(path);
        return 1;
    }

    size_t bytesRead = fread(rom, 1, sizeof(rom), romFile);
    fclose(romFile);

    if (bytesRead == 0) {
        return 1;
    }

    memcpy(target->memory + 512, rom, bytesRead);
    return 0;
}

int initializeMachine(machine *target, char *path) {
    if (!target) return -1;

    target->pc = 512;
    target->keyboard = NULL;

    loadFont(target);
    initStack(&(target->stack));
    initDisplay(&(target->display));
    if (loadRom(target, path) != 0) return -1;

    Keypad *kb = initKeypad(HOLDMS);
    if (!kb) return -1;
    target->keyboard = kb;

    if (!initChip8Audio(&(target->audioDevice), &(target->audio))) {
        fprintf(stderr, "warning: audio init failed, continuing silently\n");
    }

    return spawnWorker(target);
}

int reloadMachine(machine *target, char *path) {
    if (!target) return -1;
    if (!path) return -1;
    printf("Test1\n");
    FILE *file = fopen(path, "rb");
    if (!file) return 1;
    fread(target, 1, sizeof(machine), file);
    fclose(file);
    return 0;
}