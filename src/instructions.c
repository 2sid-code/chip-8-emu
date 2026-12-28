#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include "instructions.h"
#include "display.h"
#include "stack.h"
#include "components.h"
#include <stdlib.h>
#include "keyboard.h"
#include <string.h>
#include <time.h>

volatile sig_atomic_t running = 1;

static void sleepMs(long ms) {
    struct timespec ts = {
        .tv_sec = ms / 1000,
        .tv_nsec = (ms % 1000) * 1000000L
    };
    nanosleep(&ts, NULL);
}
int randomByte() {
    return rand() % 256;
}

int renderSprite(machine *target, uint16_t memAddr, uint8_t x, uint8_t y, uint8_t size) {
    uint8_t x0 = x % 64;
    uint8_t y0 = y % 32;
    uint8_t collision = 0;

    for (int i = 0; i < size; i++) {
        uint8_t py = y0 + i;
        if (py >= 32) break; // clip bottom edge

        uint8_t currentByte = target->memory[memAddr + i];
        for (int j = 0; j < 8; j++) {
            uint8_t px = x0 + j;
            if (px >= 64) break; // clip right edge

            uint8_t currentBit = (currentByte >> (7 - j)) & 0x01;
            if (currentBit) {
                if (xorSetPixel(&target->display, px, py, 0xFF)) {
                    collision = 1;
                }
            }
        }
    }

    draw(&target->display);
    return collision;
}

INST_ERR execute(machine *target) {
    while (target->pc <= 4094u) {
        uint16_t instruction = (uint16_t)(
            ((uint16_t)target->memory[target->pc] << 8) |
            (uint16_t)target->memory[target->pc + 1u]
        );
        target->pc += 2u;

        uint16_t nibble1 = instruction & 0xF000u;
        uint8_t x = (uint8_t)((instruction & 0x0F00u) >> 8);
        uint8_t y = (uint8_t)((instruction & 0x00F0u) >> 4);
        uint8_t kk = (uint8_t)(instruction & 0x00FFu);

        switch (nibble1) {
            case 0x0000u:
                switch (instruction & 0x00FFu) {
                    case 0x00E0u:
                        clear(&target->display);
                        break;

                    case 0x00EEu:
                        if (pop(&target->stack, &target->pc) != 0) return STACK_EMPTY;
                        break;
                }
                break;

            case 0x1000u:
                target->pc = instruction & 0x0FFFu;
                break;

            case 0x2000u:
                if (push(&target->stack, target->pc) != 0) return STACK_OVERFLOW;
                target->pc = instruction & 0x0FFFu;
                break;

            case 0x3000u:
                if (target->regfile[x] == kk) target->pc += 2u;
                break;

            case 0x4000u:
                if (target->regfile[x] != kk) target->pc += 2u;
                break;

            case 0x5000u:
                if (target->regfile[x] == target->regfile[y]) target->pc += 2u;
                break;

            case 0x6000u:
                target->regfile[x] = kk;
                break;

            case 0x7000u:
                target->regfile[x] = (uint8_t)(target->regfile[x] + kk);
                break;

            case 0x8000u:
                switch (instruction & 0x000Fu) {
                    case 0x0000u:
                        target->regfile[x] = target->regfile[y];
                        break;

                    case 0x0001u:
                        target->regfile[x] |= target->regfile[y];
                        break;

                    case 0x0002u:
                        target->regfile[x] &= target->regfile[y];
                        break;

                    case 0x0003u:
                        target->regfile[x] ^= target->regfile[y];
                        break;

                    case 0x0004u: {
                        uint16_t sum = (uint16_t)target->regfile[x] + (uint16_t)target->regfile[y];
                        target->regfile[0xF] = (sum > 255u) ? 1u : 0u;
                        target->regfile[x] = (uint8_t)sum;
                        break;
                    }

                    case 0x0005u: {
                        uint8_t vx = target->regfile[x];
                        uint8_t vy = target->regfile[y];
                        target->regfile[0xF] = (vx >= vy) ? 1u : 0u;
                        target->regfile[x] = (uint8_t)(vx - vy);
                        break;
                    }

                    case 0x0006u: {
                        uint8_t vx = target->regfile[x];
                        target->regfile[0xF] = vx & 0x1u;
                        target->regfile[x] = (uint8_t)(vx >> 1);
                        break;
                    }

                    case 0x0007u: {
                        uint8_t vx = target->regfile[x];
                        uint8_t vy = target->regfile[y];
                        target->regfile[0xF] = (vy >= vx) ? 1u : 0u;
                        target->regfile[x] = (uint8_t)(vy - vx);
                        break;
                    }

                    case 0x000Eu: {
                        uint8_t vx = target->regfile[x];
                        target->regfile[0xF] = (uint8_t)((vx & 0x80u) >> 7);
                        target->regfile[x] = (uint8_t)(vx << 1);
                        break;
                    }

                }
                break;

            case 0xA000u: {
                target->regI = instruction & 0x0FFFu;
                break;
            }

            case 0xB000u: {
                target->pc = (instruction & 0x0FFFu) + target->regfile[0];
                break;
            }

            case 0xC000u: {
                target->regfile[x] = randomByte() & kk;
                break;
            }

            case 0xD000u: {
                uint8_t n = instruction & 0x000Fu;
                uint8_t collision = renderSprite(
                    target,
                    target->regI,
                    target->regfile[x],
                    target->regfile[y],
                    n
                );
                target->regfile[0xF] = collision;
                break;
            }
            case 0xE000u: {
                switch (instruction & 0x00FFu) {
                    case 0x009E: {
                        if (keypadIsDown(target->keyboard, target->regfile[x])) {
                            target->pc += 2;
                        };
                        break;

                    }

                    case 0x00A1u: {
                        if (!keypadIsDown(target->keyboard, target->regfile[x])) {
                            target->pc += 2;
                        };
                        break;

                    }
                    default: ;
                }
            break;
            }

            case 0xF000u: {
                switch (instruction & 0x00FFu) {
                    case 0x0007u: {
                        target->regfile[x] = target->regDelay;
                        break;
                    }

                    case 0x000Au: {
                        target->regfile[x] = keypadWaitKey(target->keyboard);
                        break;
                    }

                    case 0x0015u: {
                        target->regDelay = target->regfile[x];
                        break;
                    }

                    case 0x0018u: {
                        target->regSound = target->regfile[x];
                        break;
                    }

                    case 0x001Eu: {
                        target->regI += target->regfile[x];
                        break;
                    }

                    case 0x0029: {
                        target->regI = (uint16_t)((target->regfile[x] & 0x0Fu) * 5u);
                        break;
                    }

                    case 0x0033u: {
                        if ((uint32_t)target->regI + 2u >= 4096u) return UNDEFINED;
                        target->memory[target->regI] = (uint8_t)(target->regfile[x] / 100u);
                        target->memory[target->regI + 1u] = (uint8_t)((target->regfile[x] / 10u) % 10u);
                        target->memory[target->regI + 2u] = (uint8_t)(target->regfile[x] % 10u);
                        break;
                    }

                    case 0x0065u: {
                        if ((uint32_t)target->regI + x >= 4096u) return UNDEFINED;
                        memcpy(target->regfile, target->memory + target->regI, x + 1);
                        target->regI += (uint16_t)(x + 1);
                        break;
                    }

                    case 0x0055u: {
                        if ((uint32_t)target->regI + x >= 4096u) return UNDEFINED;
                        memcpy(target->memory + target->regI, target->regfile, x + 1);
                        target->regI += (uint16_t)(x + 1);
                        break;
                    }
                }
            }



            default: ;
        }

        if (!running) {
            clear(&target->display);
            printf("Emulation interrupted!");

            keypadShutdown(target->keyboard);
            showCursor();

            FILE *dump = fopen("dump", "wb");

            if (!dump) {
                return INTERRUPTED;
            }

            fwrite(target->memory, sizeof(target->memory), 1, dump);
            fclose(dump);

            return INTERRUPTED;

        }

        sleepMs(1);
        keypadPoll(target->keyboard);
    }

    return SUCCESS;
}