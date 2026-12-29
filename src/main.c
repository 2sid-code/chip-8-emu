#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "components.h"
#include "display.h"
#include "instructions.h"
#include "keyboard.h"
#include <signal.h>

#define VERSION "Beta v0.4.0"

void onCTRLC(int sig) {
    (void)sig;
    running = 0;
}

int main(int argc, char *argv[]) {
    machine primary;
    srand((unsigned int)time(NULL));
    signal(SIGINT, onCTRLC);

    if (argc != 2) {
        printf("Usage: %s <path>", argv[0]);
        return 1;
    }

    if (!strcmp(argv[1], "version")) {
        printf("CHIP-8 EMULATOR\n%s\n\nCopyright (C) 2026 Siddharth\n", VERSION);
        return 0;
    }

    if (!strcmp(argv[1], "resume")) {
        if (reloadMachine(&primary, "dump") != 0) return 1;
        primary.keyboard = NULL; // ensure stale dump pointer is never kept
        primary.keyboard = initKeypad(HOLDMS);
        if (!primary.keyboard) return 1;
        setCursor();
        draw(&primary.display);
    }

    else {
        if (initializeMachine(&primary, argv[1]) != 0) return 1;
    }

    execute(&primary);

    FILE *dump = fopen("dump", "wb");

    if (!dump) {
        return 1;
    }

    fwrite(&primary, sizeof(primary), 1, dump);
    fclose(dump);
    return 0;
}