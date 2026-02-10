# Pico C Firmware to control a OLED display with a MATRIX pattern

Embedded systems · Control · Debugging ⚙️  
I/O 🔌, firmware 🔧, and systems that actually run 🚀

---

## Supported Targets

- RP2350 (Pico 2)

---

## Features

- Out-of-tree builds
- CMake presets (Debug / Release)
- OpenOCD flash target
- SWD debugging ready
- Modular source / lib structure

---

## OLED Config (SH1107 SPI)

OLED pins and panel quirks are centralized in:
`lib/drivers/oled_sh1107_config.h`

Common knobs:
- `OLED_PIN_MOSI`, `OLED_PIN_SCK`, `OLED_PIN_CS`, `OLED_PIN_DC`, `OLED_PIN_RST`
- `OLED_COL_OFFSET` (panel-specific column shift)
- `OLED_ROTATE_180` (flip orientation)
- `OLED_WIDTH` / `OLED_HEIGHT` (panel geometry)

Compile-time checks enforce:
- `OLED_WIDTH` and `OLED_HEIGHT` must be `64` or `128`
- `OLED_COL_OFFSET` must be `0..63`

Example (64x128 tall panel):
```c
#define OLED_WIDTH 64
#define OLED_HEIGHT 128
#define OLED_ROTATE_180 1
#define OLED_COL_OFFSET 32
```

Example (128x64 wide panel):
```c
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_ROTATE_180 0
#define OLED_COL_OFFSET 0
```

---

## Design Principles

- Explicit control over convenience
- Debug-first mindset
- Hardware-driven design
- Minimal abstractions

---

## Author

**axfer-io**  
Embedded systems · Control · Debugging  
Firmware and systems that actually run.

---

## License

MIT
