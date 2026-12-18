# STM32F401 I2C1 & SSD1306 OLED Driver

Bare-metal driver in pure C (CMSIS) for **STM32F401CCU6 (Black Pill)** to initialize and control a 128x64 monochrome OLED display (**SSD1306**) over hardware **I2C1**.

## Key Engineering Concepts
* **Hardware I2C1 (Register-Level):** Configured `I2C1` peripheral directly via registers (`CR1`, `CR2`, `CCR`, `TRISE`) in Standard Mode (100 kHz) without HAL.
* **GPIO Alternate Function (`AF4`):** Configured `PB6` (SCL) and `PB7` (SDA) as Open-Drain outputs with internal Pull-Up resistors (`PUPDR`) and mapped to `AF4`.
* **SSD1306 Initialization:** Implemented low-level I2C start/stop conditions, address transmission (`0x3C` / `0x78`), command/data stream control (`0x00` / `0x40`), and full display initialization sequence.

## Hardware Pinout

| Pin | Mode | Function |
| :--- | :--- | :--- |
| `PB6` | Alternate Function (`AF4`, Open-Drain) | `I2C1_SCL` (OLED Clock) |
| `PB7` | Alternate Function (`AF4`, Open-Drain) | `I2C1_SDA` (OLED Data) |
| `3V3` / `GND` | Power | Display power supply |

## 2D Graphics Engine (Framebuffer)
Implemented a `1024-byte` (`128 × 64` bits) software framebuffer in SRAM to render arbitrary 2D primitives before flushing the frame to the `SSD1306` GDDRAM via `I2C1`.
* **Pixel Mapping (`OLED_DrawPixel`):** Maps `(x, y)` coordinates to page bytes (`x + (y / 8) * 128`) and sets individual vertical bits (`1 << (y % 8)`).
* **Line Drawing (`OLED_DrawLine`):** Implemented integer-only **Bresenham's line algorithm** to render borders and diagonals without floating-point overhead.

## Build & Flash (CLI Workflow)
The project is decoupled from heavy IDEs and builds directly via `arm-none-eabi-gcc` and GNU Make:
* `make` — compiles C/Assembly sources and links the binary using `STM32F401CCUX_FLASH.ld`.
* `make flash` — flashes `build/firmware.bin` at `0x08000000` via `st-flash`.
* `make clean` — removes build artifacts.


![GDDRAM Envelope Pattern 1](envelope1.jpg)

![GDDRAM Envelope Pattern 2](envelope2.jpg)
