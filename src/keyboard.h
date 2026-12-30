#ifndef KEYBOARD_H
#define KEYBOARD_H
#pragma once
#define _POSIX_C_SOURCE 199309L
#include <termios.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {
    unsigned char buff[1024];
    unsigned char keys[16];
    size_t size;
} Keyboard;

void keypadShutdown(void);
uint8_t keypadWaitKey(Keyboard *keyboard);
int keypadIsDown(Keyboard *keyboard, uint8_t key);
void keypadPoll(Keyboard *keyboard);
void setupTerminal(void);

#endif //KEYBOARD_H
