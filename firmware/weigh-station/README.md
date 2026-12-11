# MakerVault Weigh Station firmware — Rev A

Draft development target, not a released or flashable firmware.

Reuse the Terminal implementation under `../rfid-terminal/MakerVault_Terminal_Firmware/` for Wi-Fi provisioning, trusted HTTPS, pairing, scoped credentials, heartbeat, RFID UID lookup and control conventions. Keep the Terminal build and release pipeline unchanged. Use a separate Weigh Station build target; extract shared modules only with regression coverage.

## Implementation gates

- [ ] Inspect current Terminal source and MakerVault device API routes, serializers, scopes and tests; document exact supported contracts before implementing network writes.
- [ ] Confirm board and wiring, select HX711 pins, verify GC9A01 library and SPI transaction compatibility.
- [ ] Implement standalone diagnostics for display, encoder, buttons, RFID and HX711; bounded sampling without blocking UI/network.
- [ ] Implement tare, signed calibration factor, persistent validated calibration, stable reading and overload/error handling. Do not silently clamp invalid readings or auto-tare a loaded platform.
- [ ] Reuse secure pairing and connection recovery; never bypass TLS validation.
- [ ] Resolve physical spool by UID, never by colour/material alone. Show unknown/ambiguous tag states; keep manufacturer tags read-only.
- [ ] Review gross weight, known spool tare and net filament weight; require explicit confirmation before inventory mutation. Verify existing API semantics, authorization and retry/idempotency; propose backend changes separately only if required.
- [ ] Support offline weighing; do not silently replay stale inventory changes.
- [ ] Compile both firmware targets and run physical acceptance tests, including repeated scans, reconnect, calibration persistence and Terminal regression checks.

See `../../hardware/weigh-station/WIRING.md` for provisional electrical mapping. Mechanical design remains separately validated; do not assume the enclosure is ready for rated loads.

## Weighing controls

Retain encoder push on GPIO6. In menus it selects the highlighted option; on the active weighing screen a debounced single press requests tare. Back exits and Confirm reviews or explicitly confirms the weight/inventory action. Show Taring… while awaiting a stable valid sample, then display zero relative weight; reject timeout, overload or sensor fault without replacing the previous tare. Require release before another action and suppress repeated tare on hold. Tare is a session zero offset, separate from persistent calibration and spool empty-weight metadata; never mutate inventory on tare. Do not automatically tare a loaded platform on startup. Clearly distinguish gross and tared readings, and do not submit a tared reading as gross spool weight. Test menu selection, weighing tare, unstable readings, held switch, sensor fault and unchanged inventory.
