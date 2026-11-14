# Engineering log: October–November 2026

Reconstructed from recorded project conversations and reported tests. Approximate dates are labeled; not a contemporaneous complete lab book.

## October: planning and architecture
- Four-person RoboMEK group with a target of completing an RC car before Christmas.
- Focus of this repository: handheld controller, ESP-NOW communication, receiver firmware and hardware integration.
- Hardware: two ESP32-S3 boards with DSX063-1 carrier/breakout, two thumb joysticks, MG996R servo, RS380 brushed motor, 10 A continuous brushed ESC (supplier listing confirmed 14 Nov; earlier 30 A description superseded).
- Transmitter MAC: `F8:5B:1B:91:81:7C`; receiver MAC: `F8:5B:1B:91:81:54`.
- Payload selected: `ControlData {int steering; int throttle;}`; normalized commands −100..100; 12-bit ADC and deadzone ±10.

## 21–25 October: communication
- Implemented ESP-NOW with Wi-Fi station mode, packet validation, a FreeRTOS queue of length one with `xQueueOverwrite`, and 500 ms signal-loss timeout.
- Sender and receiver displayed ready; joystick values arrived and signal-loss test was reported successful.
- Motor measured for CAD planning: body diameter **28.75 mm**, body length **43.6 mm**, shaft diameter **2.35 mm**, shaft length **13.25 mm**, hole spacing **16 mm**, mounting holes approximately **2 mm**.
- Original motor identification: RS380, advertised 1.5–18 V and 30,000 RPM; confirm exact part ratings later.

## 24–27 October: ESC preparation
- Soldered **XT60** ESC battery connector and a detachable motor connector with wire extensions and heat shrink.
- Earlier ESC signal wiring mentioned GPIO5; **latest physically reported signal pin is receiver GPIO14**.
- The ESC receiver-lead red wire was left disconnected because BEC capability wasn't established.
- Battery/BMS problem prompted use of bench supply. No successful motor-drive test is documented.

## 13 November: rewire, servo, failsafe
- Rewired joysticks after wires came loose. **Current working code:** LX=GPIO1; LY=GPIO2 (throttle); RX=GPIO4 (steering); RY=GPIO5. Historical right X6/Y7 is superseded.
- Powered ESP32 transmitter and USB receiver separately; Serial Plotter successfully showed steering/throttle packets.
- Used a Keysight EDU36311A triple-output supply. Photograph reported CH1 near 5 V and 0.002 A, CH2 near 5 V and 0.113 A; do not infer which device used each channel just from display.
- Added `ESP32Servo`, with MG996R signal GPIO13, mapping steering −100..100 to 45°..135°.
- The servo moved randomly even with a fixed 90° command. **Root cause was no common ground between the servo supply and receiver.**
- Connected servo/receiver ground: servo responded correctly to joystick. Tested turning off transmitter and confirmed servo returned to center on 500 ms failsafe.

## 14 November: motor drive and failsafe
- Supplier listing recorded: brushed bidirectional ESC rated 4.8–8.4 V input, 10 A continuous, 15 A for less than 5 s, 6 V/1 A BEC.
- Extended receiver using the ESP32Servo library: GPIO14 ESC signal, 50 Hz and pulse mapping of throttle −100..100 to 1000–2000 µs.
- On bench, RS380 motor responded in both directions to the joystick while the GPIO13 MG996R steering servo also worked. Both motor and servo used a shared supply output during this test; voltage/current transients not recorded.
- **Motor radio-loss failsafe was reported to work:** loss-of-message logic resets throttle to 0, mapping to the 1500 µs neutral ESC pulse. Physical stop latency was not measured.

## Handover status

**Working on bench (reported):** radio, joysticks, serial diagnostics, steering servo, bidirectional motor drive, radio-loss servo centering and motor stop.  
**Not yet verified:** actual startup/arming details, measured stop latency, loaded power behavior, battery/BMS integration, installed steering linkage and chassis motion.

Follow [roadmap](../ROADMAP.md) and [ESC test plan](esc-next-session.md) for the next work session.
