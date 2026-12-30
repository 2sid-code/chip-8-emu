#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "components.h"
#include "display.h"
#include "instructions.h"
#include "keyboard.h"
#include <signal.h>

#define VERSION "v1.1.1"

void onCTRLC(int sig) {
    (void)sig;
    running = 0;
    keypadShutdown();
    showCursor();

}

int main(int argc, char *argv[]) {
    machine primary;
    memset(&primary, 0, sizeof(primary));
    srand((unsigned int)time(NULL));
    signal(SIGINT, onCTRLC);

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    if (!strcmp(argv[1], "version")) {
        printf("CHIP-8 EMULATOR\n%s\n\nCopyright (C) 2026 Siddharth\n", VERSION);
        return 0;
    }

    setupTerminal();

    if (!strcmp(argv[1], "resume")) {
        if (reloadMachine(&primary, "dump") != 0) {
            keypadShutdown();
            showCursor();
            return 1;
        }

        setCursor();
        draw(&primary.display);
    } else {
        if (initializeMachine(&primary, argv[1]) != 0) {
            keypadShutdown();
            showCursor();
            return 1;
        }
    }

    INST_ERR err = execute(&primary);

    keypadShutdown();
    showCursor();

    if (err != INTERRUPTED) {
        FILE *dump = fopen("dump", "wb");
        if (!dump) {
            return 1;
        }
        fwrite(&primary, sizeof(primary), 1, dump);
        fclose(dump);
    }

    return (err == SUCCESS || err == INTERRUPTED) ? 0 : 1;
}