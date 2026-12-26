//
// Created by sid on 12/26/26.
//

#ifndef STACK_H
#define STACK_H
#include <stdint.h>

typedef struct {
    int top;
    uint16_t data[16];

} Stack;
int initStack(Stack *stack);
int push(Stack *stack, uint16_t data);
int pop(Stack *stack, uint16_t *outb);
int peek(Stack *stack, uint16_t *outb);
int isEmpty(Stack *stack);
int isFull(Stack *stack);
#endif //STACK_H