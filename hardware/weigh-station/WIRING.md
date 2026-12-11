# Weigh Station Rev A — provisional wiring

Development only; not yet approved for soldering. Based on the Terminal Rev C.3 wiring in `../rfid-terminal/WIRING.md`. Confirm the exact ESP32-S3 board and module silkscreens first.

| Signal | Proposed GPIO | Notes |
|---|---:|---|
| Shared SPI SCK | 12 | GC9A01 and MFRC522 |
| Shared SPI MOSI | 11 | Both peripherals |
| RFID MISO | 13 | Display readback unused |
| RFID CS | 10 | SDA/SS on SPI reader |
| RFID RST | 9 | IRQ unconnected |
| TFT CS | 1 | Independent select |
| TFT DC | 2 | Command/data |
| TFT RST | 43 | Retained Terminal mapping; verify UART use |
| Encoder A/B/SW | 4/5/6 | Active-low switch |
| Back / Confirm | 7/8 | Switches to ground, pull-ups |
| HX711 DOUT | TBD | Verify exposed unused GPIO |
| HX711 PD_SCK | TBD | Verify exposed unused GPIO |

Use common ground and 3.3 V logic. Verify display supply and backlight current limiting, regulator capacity, and HX711 breakout supply/logic configuration before power-up. Never connect a 5 V output directly to ESP32 GPIO. Identify load cell excitation and signal pairs from its datasheet or measurements, not wire colour alone. Connect to HX711 E+/E-/A+/A- only after identification. Keep analog leads away from SPI and RFID antenna. Keep both SPI chip selects inactive when idle. Do not use USB, boot-strapping or flash pins for new signals without board verification.

Bring-up: continuity and supply checks; display alone; controls; RFID read-only; HX711 raw samples; combined SPI operation; tare and calibration with known masses; stability and drift tests. No rated-load test until mechanical load path is approved.
