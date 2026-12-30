#define _POSIX_C_SOURCE 199309L
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <stdio.h>
#include <unistd.h>
#include "keyboard.h"
#include <stdint.h>
#include <time.h>
#include "instructions.h"

struct termios originalSettings;

static void sleepMs(long ms) {
    struct timespec ts = {
        .tv_sec = ms / 1000,
        .tv_nsec = (ms % 1000) * 1000000L
    };
    nanosleep(&ts, NULL);
}

void keypadShutdown(void) {
    write(STDOUT_FILENO, "\x1b[<u\x1b[?25h", 10);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &originalSettings);
}

void setupTerminal(void) {
    tcgetattr(STDIN_FILENO, &originalSettings);
    struct termios raw = originalSettings;

    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_iflag &= ~(IXON);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    write(STDOUT_FILENO, "\x1b[>2u", 5);
}

int getKeyIndex(char key) {
    char keys[] = "x123qwaesdzrcfvb";
    for (int i = 0; i < 16; i++) {
        if (key == keys[i]) return i;
    }
    return -1;
}

static void consumeBytes(Keyboard *keyboard, size_t count) {
    if (count >= keyboard->size) {
        keyboard->size = 0;
        return;
    }
    memmove(keyboard->buff, keyboard->buff + count, keyboard->size - count);
    keyboard->size -= count;
}

void keypadPoll(Keyboard *keyboard) {
    if (keyboard->size < sizeof(keyboard->buff)) {
        ssize_t n = read(STDIN_FILENO, keyboard->buff + keyboard->size, sizeof(keyboard->buff) - keyboard->size);
        if (n > 0) {
            keyboard->size += (size_t)n;
        }
    }

    while (keyboard->size > 0) {
        if (keyboard->buff[0] != 0x1b) {

            if (keyboard->buff[0] == 'p') {
                running = 0;
            }

            int index = getKeyIndex((char)keyboard->buff[0]);
            if (index != -1) {
                keyboard->keys[index] = 0xFF;
            }
            consumeBytes(keyboard, 1);
            continue;
        }

        if (keyboard->size < 2) {
            return;
        }

        if (keyboard->buff[1] != '[') {
            consumeBytes(keyboard, 1);
            continue;
        }

        size_t end = 0;
        int foundU = 0;
        int malformed = 0;

        for (size_t i = 2; i < keyboard->size; i++) {
            unsigned char c = keyboard->buff[i];

            if (c == 'u') {
                end = i;
                foundU = 1;
                break;
            }

            if (c < 0x20 || c > 0x3f) {
                malformed = 1;
                break;
            }
        }

        if (malformed) {
            consumeBytes(keyboard, 1);
            continue;
        }

        if (!foundU) {
            return;
        }

        int codepoint = 0;
        size_t i = 2;
        while (i < end && keyboard->buff[i] >= '0' && keyboard->buff[i] <= '9') {
            codepoint = codepoint * 10 + (keyboard->buff[i] - '0');
            i++;
        }

        int isRelease = 0;
        for (size_t j = 2; j < end; j++) {
            if (keyboard->buff[j] == ':' && j + 1 < end && keyboard->buff[j + 1] == '3') {
                isRelease = 1;
                break;
            }
        }

        int index = getKeyIndex((char)codepoint);
        if (index != -1) {
            keyboard->keys[index] = isRelease ? 0x00 : 0xFF;
        }

        consumeBytes(keyboard, end + 1);
    }
}

static int mapChip8ToChar(uint8_t key) {
    char keys[] = "x123qwaesdzrcfvb";
    if (key >= 16) return -1;
    return keys[key];
}

int keypadIsDown(Keyboard *keyboard, uint8_t key) {
    int keyChar = mapChip8ToChar(key);
    if (keyChar < 0) return 0;
    int keyIndex = getKeyIndex((char)keyChar);
    if (keyIndex < 0) return 0;
    return keyboard->keys[keyIndex] == 0xFF;
}


uint8_t keypadWaitKey(Keyboard *keyboard) {
    uint8_t key = 0;
    int found = 0;
    int released = 0;

    while (!found) {
        for (int i = 0; i < 16; i++) {
            if (keyboard->keys[i] == 0xFF) {
                found = 1;
                key = i;
                break;
            }
        }
        sleepMs(1);
    }

    while (!released) {
        if (keyboard->keys[key] == 0x00) {
            released = 1;
        }
        sleepMs(1);
    }

    return key;

}