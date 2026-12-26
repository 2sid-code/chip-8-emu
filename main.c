#include <stdio.h>
#include "components.h"
#include "display.h"
#include "instructions.h"
int main(void) {
    machine test;
    printf("Test\n");
    initializeMachine(&test);
    printf("Test\n");
    execute(&test);
    printf("Test\n");
    FILE* dump = fopen("dump", "wb");
    if (!dump) {
        return 1;
    }
    fwrite(&test.memory, sizeof(test.memory), 1, dump);
    fclose(dump);
    printf("Test\n");
    return 0;
}