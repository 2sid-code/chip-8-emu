#include "keyboard.h"
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

struct Keypad {
    struct termios origTerm;
    int origFlags;
    bool termSaved;
    int holdMs;
    uint64_t expireMs[16];
};

static uint64_t nowMs(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)ts.tv_nsec / 1000000ULL;
}

static int mapCharToChip8(unsigned char c) {
    switch (c) {
        case '1': return 0x1; case '2': return 0x2; case '3': return 0x3; case '4': return 0xC;
        case 'q': case 'Q': return 0x4;
        case 'w': case 'W': return 0x5;
        case 'e': case 'E': return 0x6;
        case 'r': case 'R': return 0xD;
        case 'a': case 'A': return 0x7;
        case 's': case 'S': return 0x8;
        case 'd': case 'D': return 0x9;
        case 'f': case 'F': return 0xE;
        case 'z': case 'Z': return 0xA;
        case 'x': case 'X': return 0x0;
        case 'c': case 'C': return 0xB;
        case 'v': case 'V': return 0xF;
        default: return -1;
    }
}

Keypad *keypadInit(int holdMs) {
    Keypad *kp = calloc(1, sizeof(*kp));
    if (!kp) return NULL;
    kp->holdMs = holdMs > 0 ? holdMs : 150;

    if (tcgetattr(STDIN_FILENO, &kp->origTerm) == 0) {
        struct termios raw = kp->origTerm;
        raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);

        kp->origFlags = fcntl(STDIN_FILENO, F_GETFL, 0);
        if (kp->origFlags >= 0) {
            fcntl(STDIN_FILENO, F_SETFL, kp->origFlags | O_NONBLOCK);
        }
        kp->termSaved = true;
    }
    return kp;
}

void keypadPoll(Keypad *kp) {
    if (!kp) return;

    unsigned char buf[64];
    while (1) {
        ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
        if (n <= 0) {
            if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) break;
            break;
        }
        uint64_t deadline = nowMs() + (uint64_t)kp->holdMs;
        for (ssize_t i = 0; i < n; i++) {
            int k = mapCharToChip8(buf[i]);
            if (k >= 0) {
                kp->expireMs[k] = deadline;
            }
        }
    }
}

bool keypadIsDown(const Keypad *kp, uint8_t key) {
    if (!kp || key > 0xF) return false;
    return nowMs() < kp->expireMs[key];
}

int keypadWaitKey(Keypad *kp) {
    while (1) {
        keypadPoll(kp);
        for (uint8_t k = 0; k < 16; k++) {
            if (keypadIsDown(kp, k)) return k;
        }
        struct timespec req = { .tv_sec = 0, .tv_nsec = 10 * 1000 * 1000 };
        nanosleep(&req, NULL);
    }
}

void keypadShutdown(Keypad *kp) {
    if (!kp) return;
    if (kp->termSaved) {
        tcsetattr(STDIN_FILENO, TCSANOW, &kp->origTerm);
        if (kp->origFlags >= 0) {
            fcntl(STDIN_FILENO, F_SETFL, kp->origFlags);
        }
    }
    free(kp);
}