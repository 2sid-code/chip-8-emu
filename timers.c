#include "timers.h"
#include <time.h>
#include "components.h"
#include <threads.h>

static int timerWorker(void* arg) {
    machine *target = arg;
    while (1) {
        if (target->regDelay > 0) target->regDelay--;
        if (target->regSound > 0) target->regSound--;
        struct timespec second = {.tv_sec = 1, .tv_nsec = 0};
        thrd_sleep(&second, NULL);

    }
    return 0;
}

int spawnWorker(machine *target) {
    thrd_t timeThread;
    if (thrd_create(&timeThread, timerWorker, target) != thrd_success) {
        return 1;
    }
    if (thrd_detach(timeThread) != thrd_success) return 1;
    return thrd_success;
}