#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define WIDTH 64
#define HEIGHT 32
#define ROWS (HEIGHT / 2)
#define TEXT_BUF_LEN (WIDTH * ROWS * 3 + ROWS)

typedef struct {
    uint8_t buff[WIDTH * HEIGHT];
} display;

uint16_t getIndex(uint8_t x, uint8_t y);
void clear(display *d);
int setPixel(display *d, uint8_t x, uint8_t y, uint8_t status);
int xorSetPixel(display *d, uint8_t x, uint8_t y, uint8_t status);
void setCursor(void);
void showCursor(void);
void calculateText(display *d, uint8_t *outb);
void draw(display *d);
void initDisplay(display *d);
#endif