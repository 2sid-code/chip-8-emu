#include "stack.h"

int initStack(Stack *stack) {
    stack->top = -1;
    return 0;
}

int push(Stack *stack, uint16_t data) {
    if (stack->top == 15) return 1;
    stack->data[++stack->top] = data;
    return 0;
}

int pop(Stack *stack, uint16_t *outb) {
    if (stack->top == -1) return 1;
    *outb = stack->data[stack->top];
    stack->top--;
    return 0;
}

int peek(Stack *stack, uint16_t *outb) {
    if (stack->top == -1) return 1;
    *outb = stack->data[stack->top];
    return 0;
}

int isEmpty(Stack *stack) {
    // Returns 1 if empty, otherwise 0.
    if (stack->top == -1) return 1;
    return 0;
}

int isFull(Stack *stack) {
    // Returns 1 if full, otherwise 0.
    if (stack->top == 15) return 1;
    return 0;
}