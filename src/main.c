#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "components.h"
#include "keyboard.h"
#include "instructions.h"

int main(int argc, char *argv[]) {
    srand((unsigned int)time(NULL));
    if (argc != 2) {
        printf("Usage: %s <path>", argv[0]);
    }
    machine test;
    if (initializeMachine(&test, argv[1]) != 0) {
        return 1;
    }
    execute(&test);
    keypadShutdown(test.keyboard);

    FILE *dump = fopen("dump", "wb");
    if (!dump) {
        return 1;
    }
    fwrite(&test.memory, sizeof(test.memory), 1, dump);
    fclose(dump);
    return 0;
}