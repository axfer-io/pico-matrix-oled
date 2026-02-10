#include "pico/stdlib.h"
#include "drivers.h"

#include <string.h>
#include <stdio.h>

#define CELL_W 6
#define CELL_H 8
#define COLS (OLED_WIDTH / CELL_W)
#define ROWS (OLED_HEIGHT / CELL_H)

#define FRAME_MS 60

static uint8_t framebuffer[OLED_BUF_SIZE];

static uint32_t rng_state = 0x12345678;

static inline uint8_t rand8(void) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return (uint8_t)rng_state;
}

static inline void set_pixel(uint8_t x, uint8_t y, bool on) {
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) {
        return;
    }
    uint16_t index = (y / 8) * OLED_WIDTH + x;
    uint8_t mask = 1u << (y & 7);
    if (on) {
        framebuffer[index] |= mask;
    } else {
        framebuffer[index] &= (uint8_t)~mask;
    }
}

// 5x7 font for A-Z and 0-9 (columns, LSB=top)
static const uint8_t font5x7_letters[26][5] = {
    {0x7E, 0x11, 0x11, 0x11, 0x7E}, // A
    {0x7F, 0x49, 0x49, 0x49, 0x36}, // B
    {0x3E, 0x41, 0x41, 0x41, 0x22}, // C
    {0x7F, 0x41, 0x41, 0x22, 0x1C}, // D
    {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
    {0x7F, 0x09, 0x09, 0x09, 0x01}, // F
    {0x3E, 0x41, 0x49, 0x49, 0x7A}, // G
    {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
    {0x00, 0x41, 0x7F, 0x41, 0x00}, // I
    {0x20, 0x40, 0x41, 0x3F, 0x01}, // J
    {0x7F, 0x08, 0x14, 0x22, 0x41}, // K
    {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
    {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // M
    {0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
    {0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
    {0x7F, 0x09, 0x09, 0x09, 0x06}, // P
    {0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
    {0x7F, 0x09, 0x19, 0x29, 0x46}, // R
    {0x46, 0x49, 0x49, 0x49, 0x31}, // S
    {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
    {0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
    {0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
    {0x7F, 0x20, 0x18, 0x20, 0x7F}, // W
    {0x63, 0x14, 0x08, 0x14, 0x63}, // X
    {0x03, 0x04, 0x78, 0x04, 0x03}, // Y
    {0x61, 0x51, 0x49, 0x45, 0x43}  // Z
};

static const uint8_t font5x7_digits[10][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}  // 9
};

static void draw_char(uint8_t x, uint8_t y, char c) {
    const uint8_t *glyph = NULL;
    if (c >= 'A' && c <= 'Z') {
        glyph = font5x7_letters[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        glyph = font5x7_digits[c - '0'];
    } else {
        return;
    }

    for (uint8_t col = 0; col < 5; col++) {
        uint8_t bits = glyph[col];
        for (uint8_t row = 0; row < 7; row++) {
            if (bits & (1u << row)) {
                set_pixel((uint8_t)(x + col), (uint8_t)(y + row), true);
            }
        }
    }
}

static char random_char(void) {
    uint8_t r = rand8();
    if (r & 1) {
        return (char)('A' + (r % 26));
    }
    return (char)('0' + (r % 10));
}

int main(void) {
    stdio_init_all();
    sleep_ms(1500);

    const uint LED = PICO_DEFAULT_LED_PIN;
    gpio_init(LED);
    gpio_set_dir(LED, GPIO_OUT);

    printf("Starting...\n");

    rng_state ^= time_us_32();

    oled_init();
    oled_clear();

    // Simple test: all pixels on for 1 second
    memset(framebuffer, 0xFF, sizeof(framebuffer));
    oled_show(framebuffer);
    sleep_ms(1000);
    memset(framebuffer, 0x00, sizeof(framebuffer));
    oled_show(framebuffer);

    uint8_t head[COLS];
    uint8_t length[COLS];
    uint8_t speed[COLS];

    for (uint8_t c = 0; c < COLS; c++) {
        head[c] = rand8() % ROWS;
        length[c] = (uint8_t)(2 + (rand8() % (ROWS - 1)));
        speed[c] = (uint8_t)(1 + (rand8() % 3));
    }

    uint32_t frame = 0;

    while (true) {
        gpio_put(LED, 1);
        memset(framebuffer, 0, sizeof(framebuffer));

        for (uint8_t c = 0; c < COLS; c++) {
            if ((frame % speed[c]) == 0) {
                head[c] = (uint8_t)((head[c] + 1) % ROWS);
            }

            for (uint8_t i = 0; i < length[c]; i++) {
                uint8_t row = (uint8_t)((head[c] + ROWS - i) % ROWS);
                if (i == 0 || (i & 1) == 0) {
                    draw_char((uint8_t)(c * CELL_W), (uint8_t)(row * CELL_H), random_char());
                }
            }
        }

        oled_show(framebuffer);
        frame++;
        gpio_put(LED, 0);
        sleep_ms(FRAME_MS);
    }
}
