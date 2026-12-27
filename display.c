#include "display.h"
#include <stdio.h>
#include <string.h>

uint16_t getIndex(uint8_t x, uint8_t y) {
    return (uint16_t)y * WIDTH + x;
}

void clear(display *d) {
    memset(d->buff, 0, sizeof(d->buff));
}

int setPixel(display *d, uint8_t x, uint8_t y, uint8_t status) {
    if (x >= WIDTH || y >= HEIGHT) return -1;
    uint16_t index = getIndex(x, y);
    d->buff[index] = status;
    return 0;
}

int xorSetPixel(display *d, uint8_t x, uint8_t y, uint8_t status) {
    if (x >= WIDTH || y >= HEIGHT) return 0; // out-of-bounds clips, no collision

    uint16_t index = getIndex(x, y);
    uint8_t old = d->buff[index];
    uint8_t next = old ^ status;
    d->buff[index] = next;

    // Collision = an ON pixel was turned OFF
    return (old != 0 && next == 0) ? 1 : 0;
}
void setCursor(void) {
    printf("\x1b[H");    // Set cursor location back to home
    printf("\x1b[?25l"); // Hide Cursor
}

void showCursor(void) {
    printf("\x1b[?25h");
}

void calculateText(display *d, uint8_t *outb) {
    size_t pos = 0;

    for (uint8_t y = 0; y < HEIGHT; y += 2) {
        const uint8_t *row1 = d->buff + y * WIDTH;
        const uint8_t *row2 = d->buff + (y + 1) * WIDTH;

        for (uint8_t x = 0; x < WIDTH; x++) {
            uint16_t key = ((uint16_t)row1[x] << 8) | row2[x];
            const char *glyph = " ";

            switch (key) {
                case 0xFF00: glyph = "▀"; break;
                case 0xFFFF: glyph = "█"; break;
                case 0x00FF: glyph = "▄"; break;
                case 0x0000: glyph = " "; break;
            }

            size_t len = strlen(glyph);
            memcpy(outb + pos, glyph, len);
            pos += len;
        }

        outb[pos++] = '\n';
    }

    outb[pos] = '\0';
}

void draw(display *d) {
    setCursor();
    uint8_t text[TEXT_BUF_LEN + 1];
    calculateText(d, text);
    printf("%s", (char *)text);
    fflush(stdout);
}

void initDisplay(display *d) {
    memset(d->buff, 0, sizeof(d->buff));
}