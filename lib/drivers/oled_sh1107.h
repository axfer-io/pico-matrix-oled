#pragma once

#include <stdint.h>

#include "oled_sh1107_config.h"

#define OLED_BUF_SIZE (OLED_WIDTH * OLED_HEIGHT / 8)

#if !((OLED_WIDTH == 64) || (OLED_WIDTH == 128))
#error "OLED_WIDTH must be 64 or 128"
#endif

#if !((OLED_HEIGHT == 64) || (OLED_HEIGHT == 128))
#error "OLED_HEIGHT must be 64 or 128"
#endif

#if (OLED_COL_OFFSET < 0) || (OLED_COL_OFFSET > 63)
#error "OLED_COL_OFFSET must be between 0 and 63"
#endif

void oled_init(void);
void oled_clear(void);
void oled_show(const uint8_t *buffer);
