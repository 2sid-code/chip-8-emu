//
// Created by sid on 12/26/26.
//

#ifndef UNTITLED1_INSTRUCTIONS_H
#define UNTITLED1_INSTRUCTIONS_H
#define _POSIX_C_SOURCE 199309L
#include "components.h"

typedef enum {
    SUCCESS,
    STACK_EMPTY,
    STACK_OVERFLOW,
    UNDEFINED

} INST_ERR;
INST_ERR execute(machine *target);
#endif //UNTITLED1_INSTRUCTIONS_H