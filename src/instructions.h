#ifndef UNTITLED1_INSTRUCTIONS_H
#define UNTITLED1_INSTRUCTIONS_H
#define _POSIX_C_SOURCE 199309L
#include "components.h"
#include <signal.h>

typedef enum {
    SUCCESS,
    STACK_EMPTY,
    STACK_OVERFLOW,
    UNDEFINED,
    INTERRUPTED

} INST_ERR;
INST_ERR execute(machine *target);
extern volatile sig_atomic_t running;
#endif //UNTITLED1_INSTRUCTIONS_H