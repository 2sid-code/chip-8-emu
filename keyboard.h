//
// Created by sid on 12/26/26.
//

#ifndef KEYBOARD_H
#define KEYBOARD_H
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct Keypad Keypad;

Keypad *keypadInit(int holdMs);
void    keypadPoll(Keypad *kp);
bool    keypadIsDown(const Keypad *kp, uint8_t key); // 0x0 .. 0xF
int     keypadWaitKey(Keypad *kp);                    // for Fx0A
void    keypadShutdown(Keypad *kp);
#endif //KEYBOARD_H
