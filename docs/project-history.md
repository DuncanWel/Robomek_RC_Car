# Engineering log: October–November 2026

Reconstructed from recorded project conversations and reported tests. Approximate dates are labeled; not a contemporaneous complete lab book.

## October: planning and architecture
- Four-person RoboMEK group with a target of completing an RC car before Christmas.
- Focus of this repository: handheld controller, ESP-NOW communication, receiver firmware and hardware integration.
- Hardware: two ESP32-S3 boards with DSX063-1 carrier/breakout, two thumb joysticks, MG996R servo, RS380 brushed motor, 30 A-class brushed ESC.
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

## Handover status

**Working:** radio, joysticks, serial diagnostics, steering servo, signal-loss recenter.  
**Not working or not yet verified:** ESC arming, motor drive, battery/BMS integration, installed steering linkage, chassis motion.

Follow [roadmap](../ROADMAP.md) and [ESC test plan](esc-next-session.md) for the next work session.
