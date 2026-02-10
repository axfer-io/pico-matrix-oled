#include "oled_sh1107.h"

#include "hardware/gpio.h"
#include "hardware/spi.h"
#include "pico/stdlib.h"
#include <string.h>

#include "oled_sh1107_config.h"

#define OLED_SPI_BAUD 8 * 1000 * 1000

static void oled_write_cmd(uint8_t cmd) {
    gpio_put(OLED_PIN_DC, 0);
    gpio_put(OLED_PIN_CS, 0);
    spi_write_blocking(OLED_SPI, &cmd, 1);
    gpio_put(OLED_PIN_CS, 1);
}

static void oled_write_data(const uint8_t *data, size_t len) {
    gpio_put(OLED_PIN_DC, 1);
    gpio_put(OLED_PIN_CS, 0);
    spi_write_blocking(OLED_SPI, data, len);
    gpio_put(OLED_PIN_CS, 1);
}

static void oled_set_column(uint8_t col) {
    uint8_t c = (uint8_t)(col + OLED_COL_OFFSET);
    oled_write_cmd((uint8_t)(0x00 | (c & 0x0F)));
    oled_write_cmd((uint8_t)(0x10 | (c >> 4)));
}

void oled_init(void) {
    spi_init(OLED_SPI, OLED_SPI_BAUD);
    spi_set_format(OLED_SPI, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(OLED_PIN_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(OLED_PIN_SCK, GPIO_FUNC_SPI);

    gpio_init(OLED_PIN_CS);
    gpio_set_dir(OLED_PIN_CS, GPIO_OUT);
    gpio_put(OLED_PIN_CS, 1);

    gpio_init(OLED_PIN_DC);
    gpio_set_dir(OLED_PIN_DC, GPIO_OUT);
    gpio_put(OLED_PIN_DC, 0);

    gpio_init(OLED_PIN_RST);
    gpio_set_dir(OLED_PIN_RST, GPIO_OUT);

    // Reset
    gpio_put(OLED_PIN_RST, 0);
    sleep_ms(50);
    gpio_put(OLED_PIN_RST, 1);
    sleep_ms(50);

    // SH1107 init sequence (auto based on OLED_WIDTH/HEIGHT)
    const uint8_t init_cmds[] = {
        0xAE,       // Display OFF
        0xDC, 0x00, // Display start line
        0x81, 0x4F, // Contrast
        OLED_ROTATE_180 ? 0xA1 : 0xA0, // Segment remap
        OLED_ROTATE_180 ? 0xC8 : 0xC0, // COM scan direction
        0xA8,
#if OLED_HEIGHT == 64
        0x3F,       // Multiplex ratio (64)
#else
        0x7F,       // Multiplex ratio (128)
#endif
        0xD3,
#if OLED_HEIGHT == 64
        0x60,       // Display offset (128x64 panels)
#else
        0x00,       // Display offset (64x128 panels)
#endif
        0xD5, 0x51, // Display clock
        0xD9, 0x22, // Pre-charge
        0xDB, 0x35, // VCOM
        0xAD, 0x80, // DC-DC
        0xA4,       // Display ON resume
        0xA6,       // Normal display
        0xAF        // Display ON
    };

    for (size_t i = 0; i < sizeof(init_cmds); i++) {
        oled_write_cmd(init_cmds[i]);
    }
}

void oled_clear(void) {
    uint8_t zero[OLED_WIDTH];
    memset(zero, 0, sizeof(zero));
    for (uint8_t page = 0; page < (OLED_HEIGHT / 8); page++) {
        oled_write_cmd(0xB0 | page); // page address
        oled_set_column(0);
        oled_write_data(zero, sizeof(zero));
    }
}

void oled_show(const uint8_t *buffer) {
    for (uint8_t page = 0; page < (OLED_HEIGHT / 8); page++) {
        oled_write_cmd(0xB0 | page);
        oled_set_column(0);
        oled_write_data(&buffer[page * OLED_WIDTH], OLED_WIDTH);
    }
}
