# LB_420_BW — 4.2" black and white e-paper (400 × 300)

```cpp
LB_EPaper display(LB_420_BW);        // the bare panel, on the library's ESP32-S3 pins
```

A 4.2" black-and-white panel, 400 × 300, on the Solomon SSD1683 — the glass
GoodDisplay sells as GDEY042T81. The other 4.2" black-and-white panel in this library,
`LB_WFT0420CZ15`, is an older UC8176 panel and is driven differently.

> **Not yet verified on hardware.** The refresh times below are estimates. The
> entry will be updated with measured values after the first run.

## Specification

| | |
|---|---|
| Size | 4.2 inch (label MF420M005F5915) |
| Resolution | 400 × 300, landscape at rotation 0 |
| Inks | black, white |
| Controller | SSD1683: the SSD1680 command set with a 400-source, 300-gate RAM |
| Interface | 4-wire SPI + DC, RST, BUSY. 3.3 V — never 5 V |
| BUSY | high = busy |
| Partial refresh | yes: the panel's own OTP partial waveform |

## How it is driven

The same cycles as the SSD1680 panels (`LB_EPD.cpp`):

- **Full:** hardware reset, SWRESET, the RAM window set to 50 bytes × 300
  rows, the frame written to both 0x24 (new) and 0x26 (previous), 0x22 0xF7,
  0x20.
- **Partial** (`flush(LB_FLUSH_PARTIAL)`): hardware reset only (SWRESET would
  clear the previous frame), 0x3C 0x80, the frame written to 0x24 only,
  0x22 0xFF, 0x20.

Both end in deep sleep mode 1, which keeps the RAM for the next partial update.
Do a full refresh every 20–30 partial ones to clear ghosting.

## Wiring

| | CS | DC | RST | BUSY | SCK | MOSI |
|---|---|---|---|---|---|---|
| `LB_420_BW` (ESP32-S3 default) | 10 | 2 | 42 | 41 | 12 | 11 |

Other pins: `setWiring()`.

## Measured refresh time

To be measured. Estimates in the panel table: full ~3.5 s, partial ~1 s.
