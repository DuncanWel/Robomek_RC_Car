# RoboMEK RC car roadmap

Baseline: **13 November 2026**. Target: working car before Christmas 2026.

## Completed and verified

- [x] Two ESP32-S3 boards configured with ESP-NOW
- [x] Two analog joystick modules connected to transmitter, active axes X4 and Y2
- [x] Normalized steering and throttle −100..100 with ±10 dead zone
- [x] Receiver packet validation and latest-packet FreeRTOS queue
- [x] 500 ms loss-of-signal failsafe and servo recentring
- [x] XT60 battery and removable motor connectors soldered, insulated
- [x] MG996R steering responding to joystick through GPIO13
- [x] Missing common-ground servo fault diagnosed and corrected
- [x] Bidirectional RS380 motor drive observed on bench from transmitter throttle (14 Nov)
- [x] Receiver drives both servo on GPIO13 and ESC on GPIO14
- [x] Radio-loss motor failsafe reported successful in bench test (14 Nov; no measured stop time)

## Milestone 1 — motor bench test (NEXT)

- [x] Record supplied ESC listing: 4.8–8.4 V input, 10 A continuous, 15 A peak <5 s, 6 V 1 A BEC.
- [ ] Verify actual ESC physical module, neutral pulse, arming/reverse protocol and polarity.
- [ ] Check full-charge voltage of battery and whether it is compatible with ESC.
- [ ] Inspect ESC solder joints, polarity, current-limited PSU settings and ground connection.
- [ ] Secure RS380 motor before applying any power; keep rotating parts clear.
- [x] Send ESC pulse commands through receiver GPIO14; 1500 µs neutral inferred from working bidirectional test (still verify startup behavior).
- [x] Map received throttle −100..100 to 1000..2000 µs ESC commands.
- [x] Test forward and reverse motor rotation on bench.
- [x] Test **actual motor stop on radio loss** under bench conditions (reported successful 14 Nov; stop latency not measured).
- [ ] Document neutral at center explicitly, measure motor stopping time, and re-test after mounting and under load.
- [x] Document 14 Nov bench readings including a 5 A current-limit event and 4.054 V sag.
- [x] Reproduce 5 A current-limit event with servo removed from the ESC/motor supply output (14 Nov).
- [x] Identify 5 A trigger: brief current-limited event on sudden full-throttle startup or direction reversal, not during gradual throttle changes (user-reported 14 Nov).
- [x] Implement throttle slew-rate limiting in submitted receiver code (25 µs per ~50 ms loop); preserve direct 1500 µs failsafe.
- [ ] Characterize peak and sustained current with controlled measurements; sampled Test 3 video shows ~4.999 V and up to 2.300 A, but cannot rule out short 5 A spikes.
- [ ] Consider neutral dwell for direction reversal and tune slew rate under realistic load.
- [x] Manual 25 µs ramp CV/CC test: user observed CV throughout and displayed voltage ≥4.9 V; no visible 5 A limit event (14 Nov, bench only).
- [ ] Measure true startup/steady current on appropriately rated equipment, and check motor/free shaft rotation with power removed.
- [ ] Eliminate ESC input sag below 4.8 V using suitably rated motor power design before mobile integration.
- [ ] Record firmware versions, sustained/starting current, measured peaks and repeated safe test results.

**Acceptance:** Motor responds to transmitter (**achieved**) and stops on radio loss (**bench test reported passed**); center/under-load verification and stop latency remain.

## Controller and firmware improvements (user-owned)

- [ ] **Next priority: neutral-to-arm interlock.** On startup or after loss of ESP-NOW, keep ESC at 1500 µs neutral until a fresh valid control packet with centered throttle is received. Do not allow an already-held throttle to restart the motor automatically. Confirm that immediate loss-of-radio neutral still bypasses ramping.
- [ ] Add a short neutral hold for forward/reverse transitions, after confirming the ESC's braking/reversal behavior.
- [ ] Test controller reconnection, startup behavior, packet loss, and ESP-NOW range.
- [ ] Clean up controller wiring / enclosure and document the transmitter/receiver pin maps.

## Optional — only if time permits

- [ ] **Joystick end-travel saturation / calibration.** Steering joystick reaches raw ADC 0/4095 at ~60–70% of stick movement. Multimeter measured ~3.20 V when ADC reached 4095 and ~3.34 V at full travel. First characterize whether ADC clips (ESP32-S3 3.1 V nominal measurement range) and joystick nonlinear travel; optionally test a suitable voltage divider and/or calibrated response curve, or choose a joystick with a better usable range. Low priority since current controller works; do not spend time until critical firmware and integration are complete.

## Milestone 2 — integrated mobile power

- [ ] Resolve battery/BMS issue without bypassing protective circuitry.
- [ ] Choose regulated 5V supply for receiver and MG996R with sufficient surge capacity.
- [ ] Verify battery voltage and current under combined servo/motor load; add fuse/switch.
- [ ] Maintain common electrical ground and appropriate USB-power isolation.
- [ ] Choose independent supply for the handheld transmitter.

**Acceptance:** Both halves work independently of bench supply/USB.

## Milestone 3 — mechanical assembly

- [ ] Mount servo and center steering linkage.
- [ ] Calibrate safe steering endpoints so servo never stalls at mechanical limits.
- [ ] Install motor, transmission, wheels and electronics.
- [ ] Protect against exposed power wiring, vibration and loose jumper connections.
- [ ] Design/3D-print controller housing and add strain relief.

**Acceptance:** Car steers and drives without mechanical binding.

## Milestone 4 — integration, validation and presentation

- [ ] Joint throttle/steering test; emergency stop and loss-of-radio tests.
- [ ] Test low-speed driving in open area; record range, reliability and battery life.
- [ ] Tune servo angle limits and throttle response, check temperature/current.
- [ ] Capture wiring schematic, photos/video, exact components and library versions.
- [ ] Document each team member's contribution and obtain team approval before publishing.

**Acceptance:** Demonstrable repeatable driving car and reproducible build documentation.
