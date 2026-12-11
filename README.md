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

## Hardware Setup

![Breadboard Overview](photo1.jpg)

![Close-up Wiring](photo2.jpg)
