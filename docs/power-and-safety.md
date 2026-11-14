# Power architecture and electrical safety

## Proven bench arrangement (13 November)

- Handheld ESP32 transmitter powered from a properly regulated 5 V input via supported 5V/VIN terminal; its joystick modules powered from **3V3**, not 5 V.
- Receiver ESP32 USB-powered for Serial Monitor/Plotter.
- MG996R powered externally from a suitable regulated **5–6 V** supply; it draws more current than ESP32 3V3 can provide.
- MG996R **brown ground and receiver ESP32 GND connected**; this fixed erratic motion and enabled steering.
- Keysight EDU36311A triple-output bench supply shown in test photos. Supply reading alone does not establish load identity or servo current spikes.
- ESC / RS380 **not yet energized together in a verified run**.

## Proposed final vehicle architecture (design, not yet validated)

```mermaid
flowchart TD
  B[2S battery: verify full-charge voltage and chemistry] --> ESC[Brushed ESC: verify max input]
  ESC --> M[RS380 brushed motor]
  B --> REG[5 V buck converter: sized for surge current]
  REG --> RX[ESP32-S3 receiver: 5V/VIN if supported]
  REG --> S[MG996R servo: 5 V power]
  RX -->|GPIO13 servo PWM| S
  RX -.->|GPIO14 pending ESC control| ESC
  G[Shared ground / return] --- B
  G --- ESC
  G --- REG
  G --- RX
  G --- S
```

Transmitter is a physically separate controller requiring its **own** regulated supply.

A single buck converter for ESP32 and servo is feasible only if voltage transients and current draw are measured and acceptable. An independent servo rail with correct common ground is another option.

## Before energizing the ESC

1. Supplied ESC listing specifies 4.8–8.4 V input and 6 V 1 A BEC; verify physical unit, polarity and neutral/arming sequence from reliable labels or manufacturer instructions.
2. Confirm battery chemistry and maximum charged voltage. A 7.6 V nominal 2S pack may charge well above 8 V.
3. **Never** turn a shared bench rail up from 5 V to 7.6 V while the ESP32 or servo remains connected.
4. Verify wiring with supply output **off**, meter polarity and continuity, and secure grippers against accidental shorts.
5. ESC battery input uses suitable power wiring; motor-current return **must not** be routed through ESP32 GND.
6. Check ESC receiver signal ground with ESP32 ground. Keep possible BEC red wire insulated until function/rating is established.
7. Secure motor physically and keep shaft, clothing, hair, fingers and wires away before energizing.
8. Begin with a known neutral command and conservative current-limited bench test; watch for resets, heat and unexpected motor motion.
9. Do not bridge independently regulated power rails or simultaneously USB-power and externally 5V-power the receiver unless the board's power path is checked.
10. Final car: suitable switch, fuse/protection, strain relief, connectors, and intact battery BMS. Do not bypass BMS to work around a problem.

## Current unknowns

- ESC listing says 4.8–8.4 V, 10 A continuous, 15 A under 5 s peak, and 6 V 1 A BEC; physical module identity, arming pulse timing, and reverse behavior remain unverified.
- Battery chemistry, full-charge voltage, BMS operation and capacity.
- Buck converter model/current rating. A regulated 5V 3A-class supply is only an initial design target, not proof of adequacy for peaks.
- Combined servo + motor current transients and correct grounding under load.
