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

## GDDRAM Pattern Rendering
Switched the display from hardware test mode (`0xA5`) to normal RAM-driven output (`0xA4`) with **Horizontal Addressing Mode** (`0x20`, `0x00`).

* **Memory Mapping:** Each transmitted data byte (`0x40` control prefix) fills a vertical column of 8 pixels (`D0` = top, `D7` = bottom) within the active page (`PAGE0`–`PAGE7`).
* **Stripe Pattern:** Writing `0x0F` (`0b00001111`) across all 1024 bytes (`128 columns × 8 pages`) illuminates the upper 4 pixels of every page, creating 8 sharp horizontal stripes across the `128×64` matrix.

![GDDRAM Zebra Pattern 1](zebra1.jpg)

![GDDRAM Zebra Pattern 2](zebra2.jpg)
