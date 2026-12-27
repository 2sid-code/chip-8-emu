//
// Created by sid on 12/26/26.
//

#ifndef KEYBOARD_H
#define KEYBOARD_H
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <termios.h>

typedef struct {
    struct termios origTerm;
    int origFlags;
    bool termSaved;
    int holdMs;
    uint64_t expireMs[16];
} Keypad;

Keypad *initKeypad(int holdMs);
void    keypadPoll(Keypad *kp);
bool    keypadIsDown(const Keypad *kp, uint8_t key); // 0x0 .. 0xF
int     keypadWaitKey(Keypad *kp);                    // for Fx0A
void    keypadShutdown(Keypad *kp);
#endif //KEYBOARD_H
