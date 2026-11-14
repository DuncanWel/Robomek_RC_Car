# Power architecture and electrical safety

## Proven bench arrangement (13 November)

- Handheld ESP32 transmitter powered from a properly regulated 5 V input via supported 5V/VIN terminal; its joystick modules powered from **3V3**, not 5 V.
- Receiver ESP32 USB-powered for Serial Monitor/Plotter.
- MG996R powered externally from a suitable regulated **5–6 V** supply; it draws more current than ESP32 3V3 can provide.
- MG996R **brown ground and receiver ESP32 GND connected**; this fixed erratic motion and enabled steering.
- Keysight EDU36311A triple-output bench supply shown in test photos. Supply reading alone does not establish load identity or servo current spikes.
- On **14 November**, ESC/RS380 motor and MG996R were operated together on a shared bench output, with bidirectional motion and radio loss fail-safe reported by the project member. This confirms functional bench control, **not** loaded current capability.
- A **second video** captured the 5 V/5 A Keysight channel at approximately **4.054 V and 5.000 A around 28 s** (set point 5 V; current limit 5 A). This is an observed current-limited voltage sag and must be resolved before relying on this power arrangement.

## Separate-supply bench result (14 November)

A subsequent bench test separated the ESC/RS380 (Keysight CH1, 6 V/5 A limit) from the MG996R (CH2, 5 V/1 A limit), retaining common control grounds. Both operated simultaneously without reported servo twitching or current limiting, and CH2 remained above 4.9 V. This is strong evidence that shared power/ground disturbances contributed to the earlier fault. **CH2's 1 A output is not a proven adequate servo supply under installed steering load.** The final vehicle should provide motor and servo separate current paths, appropriately rated regulation and a common signal ground.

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

## Power limitation observed on 14 November

The shared 5 V bench output was measured at approximately 4.999 V and 1.286 A in one sampled frame, but fell to **4.054 V / 5.000 A** in another. The ESC's supplied minimum input voltage is 4.8 V, so that observed supply sag was **below its specified operating range**. The MCU receiver was USB-powered during earlier bench tests, but the servo and ESC shared output. The original shared-rail PSU display alone does not distinguish motor from servo current. **Follow-up (14 Nov):** the user also observed the output reach its 5 A limit **with the servo not connected to the same supply output**. This isolates the issue to the motor/ESC branch for that follow-up configuration, although it does not reveal whether demand is a brief startup/reversal transient or sustained running load. The 5 A indication is a supply limit, not the motor's unconstrained current. **Follow-up:** user reports 5 A only briefly on immediate full-throttle startup or abrupt direction reversal; gradual acceleration does not trigger the limit. This supports a transient inrush/braking/reversal interpretation but does not establish actual peak or steady current. Use gentle throttle and avoid snap reversals until a suitably rated supply and motor are available.

**Immediate action:** Do not run prolonged high-current tests on the sagging shared rail; return the motor to neutral and power down if the supply enters current limit. Assess motor load and connections. For future testing, use a suitably rated motor power source and regulated servo power, **with shared signal ground** and appropriate isolation. Do not arbitrarily raise the voltage or current limit without checking device and wiring ratings.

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
