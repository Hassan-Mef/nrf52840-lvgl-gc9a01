# nRF52840 GC9A01 Face Display

A Zephyr-based embedded display prototype for the nRF52840 DK and a 240 x 240
GC9A01 SPI TFT. LVGL is used for drawing a simple animated face.

## Features

- GC9A01 initialization and RGB565 pixel transfer over SPI.
- LVGL partial rendering through a custom display flush callback.
- Two rounded rectangular eyes and an arc-based smile.
- GPIO touch input for switching between normal and touched eye geometry.
- Non-blocking blink animation prototype (left eye only).

## Hardware

| Component | nRF52840 DK connection |
|---|---|
| GC9A01 RST | P1.10 |
| GC9A01 DC | P1.11 |
| GC9A01 CS | P1.12 |
| GC9A01 SCK / SDA | Arduino SPI SCK / MOSI |
| Touch sensor IO | P0.11 |
| Power | 3.3 V and common GND |

The SPI peripheral is referenced as `arduino_spi` and configured for 8 MHz,
8-bit, MSB-first transfers. Confirm the actual board/header wiring before use.

## Software

The recovered project context used nRF Connect SDK 3.4.0, Zephyr 4.4.0,
LVGL, and the `nrf52840dk/nrf52840` board target.

Build from an initialized nRF Connect SDK / Zephyr environment:

```bash
west build -p always -b nrf52840dk/nrf52840 .
west flash
```

## Source layout

```text
src/
├── main.c       Application and LVGL integration
├── Display.c    GC9A01 low-level SPI driver
├── Display.h
├── Touch.c      Touch GPIO input driver
├── Touch.h
├── Face.c       Face objects and blink animation
└── Face.h
```

## Internship and project disclaimer

This repository contains independent learning and training exercises completed during my internship at Maanz AI. The work was created to learn and explore the nRF52840, Zephyr, SPI display interfacing, LVGL, GPIO, and basic animation concepts.

It is a standalone educational exercise and is not part of, or representative of, Maanz AI's commercial product or production firmware.
