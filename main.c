#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "components.h"
#include "keyboard.h"
#include "instructions.h"

int main(void) {
    srand((unsigned int)time(NULL));
    machine test;
    if (initializeMachine(&test) != 0) {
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