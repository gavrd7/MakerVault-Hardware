# Weigh Station Rev A — candidate bench wiring

Based on Terminal Rev C.3. Use perimeter through-holes only, as confirmed visually from the supplied board photos. Not physically validated; use temporary wiring first.

| Module | Pin | ESP32-S3 |
|---|---|---|
| GC9A01 | SCL/SCK | GPIO12 |
| GC9A01 | SDA/DIN | GPIO11 |
| GC9A01 | CS | GPIO1 |
| GC9A01 | DC | GPIO2 |
| GC9A01 | RST | GPIO9 (shared with RFID) |
| GC9A01 | VCC/GND | 3V3/GND, verify module |
| MFRC522 | SCK/MOSI/MISO | GPIO12/11/13 |
| MFRC522 | SDA/SS/RST | GPIO10/9 |
| MFRC522 | VCC/GND | 3V3/GND |
| MFRC522 | IRQ | NC |
| Encoder | CLK/DT/SW | GPIO4/5/6 |
| Encoder | VCC/GND | 3V3/GND |
| Back/Confirm | switched contact | GPIO7/8, other contact GND |
| HX711 | DOUT/DT | GPIO44 (RX) |
| HX711 | PD_SCK/SCK | GPIO43 (TX) |
| HX711 | VCC/GND | 3V3/GND, verify breakout supports 3.3 V excitation and logic |
| Load cell | excitation +/- | HX711 E+/E- |
| Load cell | signal +/- | HX711 A+/A- |

Identify load cell wires from its datasheet or measurements, not colour alone. B+/B- unused. Keep HX711 clock low when idle; do not share it with SPI. Verify regulator current budget, backlight circuit and supply stability before connecting all modules. All logic must be 3.3 V; no 5 V outputs into ESP32. Keep analog leads short and away from RFID antenna and SPI. Both SPI chip selects inactive before bus initialization. GPIO43 is also UART0 TX; use native USB CDC diagnostics, not external UART on that pin. GPIO19/20 reserved for USB; avoid strapping pins 0/3/45/46 and flash/PSRAM pins. GPIO14/15 are underside pads and unused. Enable native USB CDC on boot; GPIO43 can emit ROM boot pulses before setup, so the sketch explicitly power-cycles HX711 after initialization. Shared reset is pulsed once centrally; neither library owns the hardware reset pin. The seven-pin GC9A01 has no separate BL pin. Check RFID 3V3 clearance in carrier; remove board before soldering. Use temporary flexible wires, not final cut lengths; CAD routing and service loops remain unmeasured.

Bring-up: continuity and supply checks; display alone; controls; RFID read-only; HX711 raw samples; combined SPI operation; tare/calibration with known masses; drift and stability. No rated-load test until mechanical approval.
