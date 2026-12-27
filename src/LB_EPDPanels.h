#pragma once
/*
 * LB_EPDPanels.h - the e-paper panels this library drives.
 *
 * One entry per panel. Everything that differs between two panels on the same
 * controller is here; the refresh sequences themselves are in LB_EPD.cpp.
 *
 * (Hand-written for now, while the table is short. It moves to a panels.yaml
 * and a generator, as in Lonely Binary Display, when it grows.)
 */
#include <Arduino.h>  // VSPI / HSPI

enum LB_EPDDriver : uint8_t {
  LB_EPD_SSD1680,   // Solomon SSD1680 / SSD168x black-and-white: BUSY high = busy
  LB_EPD_SSD1677,   // Solomon SSD1677, large panels (7.5" 880 x 528): BUSY high = busy
  LB_EPD_UC8179,    // UltraChip UC8179 (7.5" 800 x 480): BUSY LOW = busy
  LB_EPD_UC8176,    // UltraChip UC8176 (4.2" 400 x 300, black and white): BUSY LOW = busy
  LB_EPD_UC8159,    // UltraChip UC8159 (7.5" 640 x 384 three-ink, 4 bits a pixel): BUSY LOW = busy
  LB_EPD_SSD1682,   // Solomon SSD1682, three-colour (1.54" 152 x 152): BUSY high = busy
  LB_EPD_JD79653A,  // FitiPower JD79653A (1.54" 200 x 200, black and white)
  LB_EPD_UC81XX_Y,  // UC81xx-family black / white / yellow (4.37" 176 x 480): BUSY LOW = busy, no init registers
  LB_EPD_UC81XX_RY, // UC81xx-family four-ink black / white / red / yellow, 2 bits a pixel (4.2" 400 x 300): BUSY LOW = busy
  LB_EPD_SSD1683,   // Solomon SSD1683 (4.2" 400 x 300), black and white or with red: the SSD1680 command set, BUSY high = busy
};

/* The pins. A board with the panel built in carries its own; a bare panel on
 * our breakout would use the kit wiring for the MCU instead. */
struct LB_EPDWiring {
  int8_t cs, dc, rst, busy, sclk, mosi;
  uint8_t spiHost;
};

struct LB_EPDPanelDef {
  const char   *id;
  const char   *name;
  LB_EPDDriver  driver;
  uint16_t      width;        // native, in pixels: the SOURCE axis (the short side
                              // on small panels; the long one on 7.5")
  uint16_t      height;       // native: the GATE axis
  uint8_t       rotation;     // how the canvas starts: the way the panel is held
  bool          mirrorGate;   // default scan runs the long axis backwards
  uint16_t      fullMs;       // measured; for timeouts and printInfo()
  uint16_t      partialMs;    // 0 = the panel has no partial refresh (colour panels)
  uint8_t       inks;         // 2 = black and white; 3 = black, white and a third ink;
                              // 4 = black, white, red and yellow
  bool          yellow;       // the third ink is yellow, not red
  const LB_EPDWiring *wiring; // fixed wiring of a board with the panel on it
  // Optional, zero for most panels (left out of an entry = 0 / false):
  uint8_t       sourceOffset; // dead source columns before the first visible one,
                              // a multiple of 8. The controller is told width +
                              // offset and every row is padded on the left.
  bool          warmup;       // power on once with the controller's defaults
                              // before the real init: some panels' boosters will
                              // not start cold with the full power settings
  int8_t        waveformTemp; // three-colour SSD168x: refresh with the waveform of
                              // this temperature, in C; 0 = of the measured one.
                              // A lower temperature is a longer, stronger waveform.
};

/* LilyGO T5 2.13" (SKU H239, T5 V2.3.1 / V2.4). Pins as LilyGO's own examples
 * construct the panel (Xinyuan-LilyGO/LilyGo-T5-Epaper-Series,
 * examples/DeepSleep: CS 5, DC 17, RST 16, BUSY 4) on the VSPI pins 18 / 23.
 * BUSY is 4 here, not the 19 of our QC rig. */
// VSPI is the classic ESP32's second user SPI bus. The name does not exist on
// the ESP32-S3, where the equivalent is FSPI - the T5 is a classic-ESP32
// board, but the library still has to compile for either.
#ifdef VSPI
  #define LB_EPD_SPI_HOST VSPI
#else
  #define LB_EPD_SPI_HOST FSPI
#endif

static const LB_EPDWiring LB_WIRING_LILYGO_T5 = {5, 17, 16, 4, 18, 23, LB_EPD_SPI_HOST};

/* Lonely Binary's own panels on an ESP32-S3 (FSPI): CS 10, DC 2, RST 42,
 * BUSY 41, SCK 12, MOSI 11. */
static const LB_EPDWiring LB_WIRING_LB_S3 = {10, 2, 42, 41, 12, 11, LB_EPD_SPI_HOST};

/* Lonely Binary FluxGrid EPaper boards, with the panel built in (ESP32-S3,
 * FSPI): CS 10, DC 13, RST 14, BUSY 39, SCK 12, MOSI 11. Every size uses
 * these pins. The boards were called FluxInk before. */
static const LB_EPDWiring LB_WIRING_FLUXGRID_EPAPER = {10, 13, 14, 39, 12, 11, LB_EPD_SPI_HOST};
#define LB_WIRING_FLUXINK_420 LB_WIRING_FLUXGRID_EPAPER   // the old name

static const LB_EPDPanelDef LB_EPD_PANELS[] = {
  /* DEPG0213BN (DKE), SSD1680, 122 x 250. Measured on a T5 (2026-09-24),
   * room temperature, internal temperature sensor: full 4189 ms, partial
   * 742 ms (one of ~60 was 863), steady to the millisecond over runs. The
   * refresh time follows the temperature - the controller picks the
   * waveform by it - so expect it to move with the weather.
   * With the scan order set explicitly (LB_EPD.cpp, setWindow) the long axis
   * needs no mirroring; the QC rig's "mirrored long axis" was a property of
   * the power-on defaults. Rotation 1 = landscape, text along the long side. */
  {"lilygo_t5_213", "LilyGO T5 2.13 inch", LB_EPD_SSD1680, 122, 250, 1,
   false, 4189, 742, 2, false, &LB_WIRING_LILYGO_T5},

  /* HINK-E0213A22-A0, 2.13" black and white, bare panel on an adapter,
   * wired to a classic ESP32 on the T5's pins. The T5's settings drive it
   * unchanged - same 122 x 250 SSD1680 geometry, same orientation.
   * Measured 2026-09-29, room temperature: full 3703 ms, partial 661 ms
   * (five in a row, all 661). */
  {"hink_e0213a22", "HINK-E0213A22 2.13 inch", LB_EPD_SSD1680, 122, 250, 1,
   false, 3703, 661, 2, false, &LB_WIRING_LILYGO_T5},

  /* !! UNVERIFIED - the HINK-E075A07 entry has not drawn a pixel: that panel
   * is believed dead. Kept so the next one can be tried in one line; not in
   * the README until it works.
   *
   * HINK-E075A07-A0, 7.5" black / white / red, 880 x 528, SSD1677 (the same
   * glass and controller as GoodDisplay GDEH075Z90 and Waveshare's 7.5" HD
   * (B)). A bare panel on an HINK adapter, wired by the user to a classic
   * ESP32 on the T5's pins. Sequence from Waveshare's EPD_7in5b_HD.c. No
   * partial refresh: every update runs the full three-colour waveform.
   * Landscape at rotation 0 - the source axis is the long one here. */
  {"hink_e075a07", "HINK-E075A07 7.5 inch BWR", LB_EPD_SSD1677, 880, 528, 0,
   false, 20000, 0, 3, false, &LB_WIRING_LILYGO_T5},

  /* HED-EPD0750-2BWR (FPC-5904 REV B), 7.5" black / white / red — 640 x 384 on
   * a UC8159, the generation GoodDisplay sold as GDEW075Z09 and Waveshare as
   * 7.5" (B) V1. NOT the 800 x 480 UC8179 its size suggests: the UC8179
   * sequence was accepted and did nothing (refresh "done" in 36 ms). Found by
   * trying drivers until one refreshed for 16.9 s. Sequence from Waveshare's
   * EPD_7in5bc.c; pixels are 4 bits each, 0 black, 3 white, 4 red.
   * Verified 2026-09-29 on a classic ESP32: colours and orientation correct,
   * BUSY 8375 ms for a full refresh. */
  {"hed_epd0750_bwr", "HED-EPD0750 7.5 inch BWR", LB_EPD_UC8159, 640, 384, 0,
   false, 8375, 0, 3, false, &LB_WIRING_LILYGO_T5},

  /* WFT0420CZ15 (ribbon marking), 4.2" black and white, 400 x 300, UC8176 —
   * the panel GoodDisplay sells as GDEW042T2 and Waveshare as 4.2" (V1).
   * Waveform from the panel's OTP (panel setting 0x1F), not host LUTs.
   * Verified 2026-09-29 on a classic ESP32: correct picture and orientation,
   * BUSY 3913 ms for a full refresh. No partial refresh yet (it needs host LUTs). */
  {"wft0420cz15", "WFT0420CZ15 4.2 inch", LB_EPD_UC8176, 400, 300, 0,
   false, 3913, 0, 2, false, &LB_WIRING_LILYGO_T5},

  /* LB_437_BWR - 4.37" black / white / red, 176 x 480, a UC81xx-family
   * controller. Measured on an ESP32-S3: BUSY 13750 ms for a full refresh of
   * any content (whole flush 14040 ms). See docs/LB_437_BWR.md. The init sends NO registers: the panel's OTP has the right
   * ones, and writing PSR / CDI / TRES either flips the picture or hangs the
   * refresh. Colour plane polarity is the library's (1 = ink); the source axis
   * is bit- and byte-reversed (LB_EPD.cpp). No partial refresh. The colour
   * plane is one ink; QC's README saw it as yellow on its unit, this one shows
   * red - `yellow` in the table only picks the LB_YELLOW / LB_RED palette.
   * Verified 2026-10-29 on an ESP32-S3: colours, red ink and orientation
   * (rotation 3, FPC on the right) are correct. */
  {"lb_437_bwr", "LB 4.37 inch BWR", LB_EPD_UC81XX_Y, 176, 480, 3,
   false, 13750, 0, 3, false, &LB_WIRING_LB_S3},

  /* LB_213_BWR - 2.13" black / white / red, 122 x 250, SSD1680 three-colour
   * (the glass GoodDisplay sells as GDEY0213Z98). Same controller and geometry
   * as the black-and-white 2.13" entries; the red plane is RAM 0x26 (1 = red),
   * the border and display-update control are set for colour, and the refresh
   * runs the whole three-colour waveform. No partial refresh.
   * Verified 2026-10-29 on an ESP32-S3: colours and orientation correct,
   * BUSY 13978 ms for any content (whole flush 14268 ms). See docs/LB_213_BWR.md. */
  {"lb_213_bwr", "LB 2.13 inch BWR", LB_EPD_SSD1680, 122, 250, 1,
   false, 13978, 0, 3, false, &LB_WIRING_LB_S3},

  /* LB_154_BWR - 1.54" black / white / red, 152 x 152 (ribbon HINK-E0154A34),
   * SSD1682 family: the command set of the 200 x 200 three-colour panels with a
   * 152-gate scan. Rotation 1: a quarter turn right of the native
   * orientation (native, rotation 0, reads upright with the FPC at the bottom). Red plane is RAM 0x26 (1 = red). No partial refresh.
   * Verified 2026-10-29 on an ESP32-S3: colours and orientation correct,
   * BUSY 16156 ms for any content (whole flush 16441 ms). See docs/LB_154_BWR.md. */
  {"lb_154_bwr", "LB 1.54 inch BWR", LB_EPD_SSD1682, 152, 152, 1,
   false, 16156, 0, 3, false, &LB_WIRING_LB_S3},

  /* LB_154_BWY - 1.54" black / white / yellow, 152 x 152 (DKE, SSD16xx family).
   * The same commands and geometry as LB_154_BWR, with a yellow third ink:
   * red-plane RAM 0x26 (1 = yellow). No partial refresh.
   * Verified 2026-10-30 on an ESP32-S3: colours (yellow ink) and orientation
   * correct. refresh (lastRefreshMs()) 23051 ms. See docs/LB_154_BWY.md. */
  {"lb_154_bwy", "LB 1.54 inch BWY", LB_EPD_SSD1682, 152, 152, 1,
   false, 23051, 0, 3, true, &LB_WIRING_LB_S3},

  /* LB_154_BW_1 - 1.54" black and white, 200 x 200 (DKE DEPG0154BNF653F10CPHO),
   * JD79653A; see refreshJD79653A() for the sequence. Waveform from the
   * panel's OTP. Rotation 1: a quarter turn right of the native orientation,
   * for the FPC on the right. No partial refresh.
   * Verified 2026-10-30 on an ESP32-S3: picture and orientation correct,
   * BUSY low 3577 ms for a full refresh. See docs/LB_154_BW_1.md. */
  {"lb_154_bw_1", "LB 1.54 inch BW (200x200)", LB_EPD_JD79653A, 200, 200, 1,
   false, 3577, 0, 2, false, &LB_WIRING_LB_S3},

  /* LB_154_BW - the 1.54" black and white panel, 152 x 152, on the
   * SSD1682 (the glass LB_154_BWR / LB_154_BWY use, without the colour ink).
   * Rotation 1 like them. No partial refresh: a PARTIAL request ran the same
   * 3471 ms waveform as a full one (measured 2026-10-30).
   * See docs/LB_154_BW.md. */
  {"lb_154_bw", "LB 1.54 inch BW", LB_EPD_SSD1682, 152, 152, 1,
   false, 3471, 0, 2, false, &LB_WIRING_LB_S3},

  /* LB_420_BWRY - 4.2" black / white / red / yellow, 400 x 300 (DKE / GYSDISPLAY
   * DEPG0420RYF668F38; label NF420N005FS915, FPC 15-22243-M0061-42_A1).
   * UC81xx-style controller, 2 bits a pixel in one RAM (0x10): 0 black,
   * 1 white, 2 yellow, 3 red. Init from the factory sample (DEPG0420RY683FxX.c),
   * as proven in the QC repository. No partial refresh. `yellow` is unused:
   * both third inks are there. See docs/LB_420_BWRY.md. */
  {"lb_420_bwry", "LB 4.2 inch BWRY", LB_EPD_UC81XX_RY, 400, 300, 0,
   false, 23500, 0, 4, false, &LB_WIRING_LB_S3},

  /* LB_266_BWR - 2.66" black / white / red, 152 x 296 (HINK-E0266A12-FPC-A01,
   * label HE266A27RF). SSD1680-class: BUSY high = busy, goes busy for a moment
   * after SWRESET (probed 2026-11-06). Same command set and colour path as
   * LB_213_BWR; only the geometry differs. Rotation 1: upright with the FPC on
   * the right. Verified 2026-11-06 on an ESP32-S3. See docs/LB_266_BWR.md. */
  {"lb_266_bwr", "LB 2.66 inch BWR", LB_EPD_SSD1680, 152, 296, 1,
   false, 14903, 0, 3, false, &LB_WIRING_LB_S3},

  /* LB_420_BWR - 4.2" black / white / red, 400 x 300 (label HS-E4.2LE-V2.1,
   * AYD-2341). UltraChip-style: BUSY low = busy, low ~109 ms after power-on
   * 0x04 (probed 2026-11-06). Driven as the UC8176 three-colour generation.
   * UNVERIFIED until first run. */
  {"lb_420_bwr", "LB 4.2 inch BWR", LB_EPD_UC8176, 400, 300, 0,
   false, 15000, 0, 3, false, &LB_WIRING_LB_S3},

  /* LB_583_BWR - 5.83" black / white / red (HINK-E0583A01-A0, label
   * HE583A02RE). UltraChip-style: BUSY low = busy, low ~55 ms after power-on
   * 0x04 (probed 2026-11-06). Driven by the UC8179 sequence at 648 x 480
   * (the GDEW0583Z83 generation). Verified 2026-11-06 on an ESP32-S3:
   * colours and orientation correct, BUSY 11 538 ms for any content.
   * See docs/LB_583_BWR.md. */
  {"lb_583_bwr", "LB 5.83 inch BWR", LB_EPD_UC8179, 648, 480, 0,
   false, 11538, 0, 3, false, &LB_WIRING_LB_S3},

  /* LB_583_BWR_1 - the second 5.83" black / white / red model, 648 x 480,
   * NOT the same as LB_583_BWR. UC8179 sequence with two quirks found on the
   * panel (2026-11-06): the visible area is source columns 16..663 of 664
   * (sourceOffset 16), and a cold power-on with the full power settings never
   * finishes unless the controller is powered on once with its defaults first
   * (warmup). Bare power-on ~142 ms (LB_583_BWR: ~55 ms). Verified on an
   * ESP32-S3. See docs/LB_583_BWR_1.md. */
  {"lb_583_bwr_1", "LB 5.83 inch BWR (2nd model)", LB_EPD_UC8179, 648, 480, 0,
   false, 18831, 0, 3, false, &LB_WIRING_LB_S3, 16, true},

  /* LB_583_BWY - the same panel as LB_583_BWR_1 with yellow ink: same
   * offset, same warm-up, a shorter waveform. Verified 2026-11-06 on an
   * ESP32-S3. See docs/LB_583_BWR_1.md. */
  {"lb_583_bwy", "LB 5.83 inch BWY", LB_EPD_UC8179, 648, 480, 0,
   false, 15810, 0, 3, true, &LB_WIRING_LB_S3, 16, true},

  /* !! UNVERIFIED - timings are estimates until measured on the panel !!
   *
   * LB_420_BW - 4.2" black and white, 400 x 300 (label MF420M005F5915; the
   * glass GoodDisplay sells as GDEY042T81). SSD1683: the SSD1680 command set
   * with a 400-source, 300-gate RAM, so it runs the SSD1680 cycles above
   * unchanged - window, full refresh (0x24 and 0x26, 0x22 0xF7) and the
   * OTP partial waveform (0x24 only, 0x22 0xFF). Landscape at rotation 0. */
  {"lb_420_bw", "LB 4.2 inch BW", LB_EPD_SSD1683, 400, 300, 0,
   false, 3500, 1000, 2, false, &LB_WIRING_LB_S3},

  /* FluxGrid EPaper 420 (was FluxInk_420) - LB_420_BWR_1 (below) on the
   * board, with the board's own pins (LB_WIRING_FLUXGRID_EPAPER). */
  {"fluxgrid_epaper_420", "Lonely Binary FluxGrid EPaper 420", LB_EPD_SSD1683, 400, 300, 0,
   false, 16935, 0, 3, false, &LB_WIRING_FLUXGRID_EPAPER},

  /* LB_420_BWR_1 - 4.2" black / white / red, 400 x 300, SSD1683 (label
   * MF420M006F6110). Not LB_420_BWR, which is a UC8176 panel. The colour cycle
   * of LB_213_BWR with 0x21 left at 0x00 0x00. No partial refresh. The
   * waveform follows the temperature: 16.9 s in a warm room, up to about 25 s
   * in a cold one. See docs/LB_420_BWR_1.md. */
  {"lb_420_bwr_1", "LB 4.2 inch BWR (2nd model)", LB_EPD_SSD1683, 400, 300, 0,
   false, 16935, 0, 3, false, &LB_WIRING_LB_S3},

  /* FluxGrid EPaper 213 - LB_213_BWR (above) on the board, with the board's
   * own pins (LB_WIRING_FLUXGRID_EPAPER). Rotation 1: landscape,
   * the ribbon cable on the right and the wheel on the left.
   * On this board the waveform of the real temperature (17.1 s at 21 C) left
   * black grey, white pinkish and thin red mixed with black; the 6 C waveform
   * is clean (compared by eye, 2026-12-27), so that is the default: 38.4 s a
   * refresh. setWaveformTemperature() trades it back for speed. */
  {"fluxgrid_epaper_213", "Lonely Binary FluxGrid EPaper 213", LB_EPD_SSD1680, 122, 250, 1,
   false, 38368, 0, 3, false, &LB_WIRING_FLUXGRID_EPAPER, 0, false, 6},
};

// ── Boards with a panel built in ─────────────────────────────
// Not sold by Lonely Binary; named after the board, so they cannot be
// confused with a product.
#define LB_LILYGO_T5_213 (&LB_EPD_PANELS[0])  // LilyGO T5 2.13", SKU H239

// ── Bare panels ──────────────────────────────────────────────
// Named after the panel's own part number. The wiring is the T5's pin set
// (CS 5, DC 17, RST 16, BUSY 4, SCK 18, MOSI 23); use setWiring() for others.
#define LB_HINK_E0213A22 (&LB_EPD_PANELS[1]) // 2.13" 250x122, black/white
#define LB_HINK_E075A07 (&LB_EPD_PANELS[2])  // 7.5" 880x528, black/white/red
#define LB_HED_EPD0750  (&LB_EPD_PANELS[3])  // 7.5" 640x384, black/white/red (UC8159)
#define LB_WFT0420CZ15  (&LB_EPD_PANELS[4])  // 4.2" 400x300, black/white

// ── Lonely Binary's own panels ───────────────────────────────
// Named LB_<size>_<inks>: size without the decimal point, then the inks.
#define LB_437_BWR (&LB_EPD_PANELS[5])        // 4.37" 480x176, black/white/red
#define LB_213_BWR (&LB_EPD_PANELS[6])        // 2.13" 250x122, black/white/red
#define LB_154_BWR (&LB_EPD_PANELS[7])        // 1.54" 152x152, black/white/red
#define LB_154_BWY (&LB_EPD_PANELS[8])        // 1.54" 152x152, black/white/yellow
#define LB_154_BW_1  (&LB_EPD_PANELS[9])      // 1.54" 200x200, black/white (JD79653A)
#define LB_154_BW (&LB_EPD_PANELS[10])      // 1.54" 152x152, black/white (SSD1682)
#define LB_420_BWRY (&LB_EPD_PANELS[11])    // 4.2" 400x300, black/white/red/yellow
#define LB_266_BWR (&LB_EPD_PANELS[12])     // 2.66" 296x152, black/white/red (SSD1680)
#define LB_420_BWR (&LB_EPD_PANELS[13])     // 4.2" 400x300, black/white/red (UC8176)
#define LB_583_BWR (&LB_EPD_PANELS[14])     // 5.83" 648x480, black/white/red (UC8179)
#define LB_583_BWR_1 (&LB_EPD_PANELS[15])   // 5.83" 648x480, black/white/red, 2nd model (UC8179, offset + warm-up)
#define LB_583_BWY (&LB_EPD_PANELS[16])     // 5.83" 648x480, black/white/yellow (same panel as LB_583_BWR_1)
#define LB_420_BW  (&LB_EPD_PANELS[17])     // 4.2" 400x300, black/white (SSD1683), partial refresh
#define LB_420_BWR_1 (&LB_EPD_PANELS[19])   // 4.2" 400x300, black/white/red, 2nd model (SSD1683)

// ── Lonely Binary boards with a panel built in ───────────────
#define LB_FLUXGRID_EPAPER_420 (&LB_EPD_PANELS[18]) // FluxGrid EPaper 420: LB_420_BWR_1 on the board's own pins
#define LB_FLUXGRID_EPAPER_213 (&LB_EPD_PANELS[20]) // FluxGrid EPaper 213: LB_213_BWR on the board's own pins
#define LB_FLUXINK_420 LB_FLUXGRID_EPAPER_420       // the 420's name when the board was called FluxInk_420
