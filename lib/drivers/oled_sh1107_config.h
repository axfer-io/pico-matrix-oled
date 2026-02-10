#pragma once

// Waveshare Pico-OLED-1.3 (SPI mode)
// Default pins below match your wiring:
// MOSI=GP11, SCK=GP10, CS=GP9, DC=GP8, RST=GP12

#ifndef OLED_SPI
#define OLED_SPI spi1
#endif

#ifndef OLED_PIN_MOSI
#define OLED_PIN_MOSI 11
#endif

#ifndef OLED_PIN_SCK
#define OLED_PIN_SCK 10
#endif

#ifndef OLED_PIN_CS
#define OLED_PIN_CS 9
#endif

#ifndef OLED_PIN_DC
#define OLED_PIN_DC 8
#endif

#ifndef OLED_PIN_RST
#define OLED_PIN_RST 12
#endif

// Some 64x128 panels need a column offset (0..63). Adjust if needed.
#ifndef OLED_COL_OFFSET
#define OLED_COL_OFFSET 32
#endif

// Set to 1 to rotate the display 180 degrees.
#ifndef OLED_ROTATE_180
#define OLED_ROTATE_180 1
#endif

// Panel geometry (in pixels)
#ifndef OLED_WIDTH
#define OLED_WIDTH 64
#endif

#ifndef OLED_HEIGHT
#define OLED_HEIGHT 128
#endif
