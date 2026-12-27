# LB_420_BWR_1 — 4.2" black, white and red e-paper (400 × 300)

```cpp
LB_EPaper display(LB_420_BWR_1);     // the bare panel, on the library's ESP32-S3 pins
LB_EPaper display(LB_FLUXGRID_EPAPER_420);   // the same panel on the FluxGrid EPaper 420 board
```

It is the panel of the Lonely Binary FluxGrid EPaper 420 board (called FluxInk_420 before; `LB_FLUXINK_420` still works). `LB_420_BWR` is a
different 4.2" three-colour panel with another controller (UC8176): the two are
not interchangeable.

## Specification

| | |
|---|---|
| Size | 4.2 inch (label MF420M006F6110) |
| Resolution | 400 × 300, landscape at rotation 0 |
| Inks | black, white, red |
| Controller | SSD1683 |
| Interface | 4-wire SPI + DC, RST, BUSY. 3.3 V — never 5 V |
| BUSY | high = busy |
| Partial refresh | no: every refresh runs the whole colour waveform |

## How it is driven

Hardware reset, SWRESET, the internal temperature sensor (0x18 0x80), the RAM
window set to 50 bytes × 300 rows, border 0x3C 0x05, black/white to 0x24
(1 = white), red to 0x26 (1 = red), 0x22 0xF7, 0x20. Then deep sleep (0x10 0x01).

## Wiring

| | CS | DC | RST | BUSY | SCK | MOSI |
|---|---|---|---|---|---|---|
| `LB_420_BWR_1` (ESP32-S3 default) | 10 | 2 | 42 | 41 | 12 | 11 |
| `LB_FLUXGRID_EPAPER_420` | 10 | 13 | 14 | 39 | 12 | 11 |

Other pins: `setWiring()`.

## Measured refresh time

The panel picks its waveform by temperature: BUSY 16.9 s in a warm room, about
25 s on a colder day.
