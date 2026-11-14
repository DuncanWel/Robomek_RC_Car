# Project photographs and media index

## Video 3: 25 µs throttle-ramping bench test (14 November 2026)

- **Original:** `Robomek_RC_Car_Motor&Servo_test3.mov` (33.87 s, 1280×720, H.264/AAC, ~44 MB)
- **Compressed local copy:** `RoboMEK_Motor_Servo_Bench_Test3_2026-11-14.mp4` (~0.7 MB, 960×540); not uploaded to GitHub
- **Firmware:** receiver ramps current ESC pulse toward joystick demand by at most 25 µs per ~50 ms loop; loss-of-radio resets throttle and actual pulse directly to 1500 µs neutral
- **PSU observation:** sampled at approximately 1-second intervals, CH1 remained ~4.999 V; largest sampled current ~2.300 A. This does **not** establish peak current or exclude brief 5 A events between samples
- **Visible scene:** Secured motor and servo test bench with Keysight supply, wiring and receiver; evidence for electronics bench testing, not finished vehicle

## Video 2: fixed close-up motor and servo demonstration (14 November 2026)

- **Original supplied:** `Robomek_RC_Car_Motor&Servo_Test2.mov`; 33.76 s, 1280×720 H.264 + AAC, approximately 45.4 MB.
- **GitHub-friendly export:** `RoboMEK_Motor_Servo_Bench_Test2_2026-11-14.mp4`; 33.7 s, 1280×720 H.264/AAC, approximately 1.4 MB; exported from original with a more efficient bitrate.
- **Video status:** Available as a local/conversation artifact; **not yet committed to this GitHub repository**.
- **Presentation:** Fixed camera angle, motor clamped near the power supply, MG996R servo clamped at center of frame, wired ESP32/ESC on the same test area. Provides a clearer, safer demonstration view than the earlier handheld-motor test.
- **Observations (from individual screen frames, not sample maxima):** At approximately 4 s the channel 1 display indicates 4.999 V / 0.017 A; at approximately 20 s it indicates 4.999 V / 1.286 A; at approximately 28 s it indicates **4.054 V / 5.000 A**, ~20.273 W, with **5.000 A set as the supply current limit**.
- **Key safety finding:** At the 28 s sampled frame the 5 V output is **current-limited**, and its terminal voltage drops well below the intended 5 V. The reading is the combined load of equipment on that supply, not a separate RS380 motor-current measurement. A loaded/current-limited motor condition cannot safely be assumed to represent normal operation. Investigate motor startup/reversing, binding and shared rail current before more high-throttle tests.
- **Limitations:** Video cannot prove instantaneous current peaks, exact joystick commands, startup waveform, radio failsafe timing or loaded chassis operation.

## Video 1: initial motor and servo bench demonstration (14 November 2026)

- **Original upload:** `Robomek_RC_Car_Motor&Servo_test.mov` (approximately 60 seconds, 1280×720, H.264 video with audio)
- **Compressed GitHub-ready copy:** `RoboMEK_Motor_Servo_Bench_Demo_2026-11-14.mp4` (540p, approximately 1.3 MB; exported from the original recording)
- **Status:** The video is available in the project conversation/local export but **is not yet committed to this repository**. Add it under `media/` and link here when uploaded.
- **Visible scene:** Test bench with Keysight EDU36311A supply, RS380 motor, ESP32-based receiver and wiring, ESC, and a free-standing steering servo. The motor is lifted in front of the setup in the second half of the clip.
- **Visible electrical indication:** Around 45 seconds, the supply display shows approximately **4.999 V, 1.368 A, and 6.841 W** on output 1. This is an instant display observation, **not** a peak-current measurement or a controlled load-characterization test. Other outputs on screen read 0 V at that moment.
- **Interpretation:** The recording supports that a physical bench demonstration was performed. It does not by itself establish motor start/stall current, loaded steering performance, battery readiness or quantified radio-loss stop latency.



The original lab photographs were supplied in the project conversation and are preserved in the companion project archive. **Images have not yet been uploaded to this GitHub repository.** Add them to `media/` when ready and update links below.

| Archive image | Subject |
|---|---|
| `2026-11-13-keysight-psu.jpg` | Keysight EDU36311A bench supply / channel readouts |
| `2026-11-13-joystick-wiring-side.jpg` | Joystick breakout connections |
| `2026-11-13-joystick-wiring-top.jpg` | Controller wiring, top view |
| `2026-11-13-transmitter-breakout.jpg` | ESP32-S3 transmitter carrier |
| `2026-11-13-joystick-wiring-front.jpg` | Joystick connections, front |
| `2026-11-13-rx-servo-esc-bench.jpg` | Servo and ESC bench arrangement |
| `2026-11-13-lab-workbench.jpg` | Whole lab workbench |
| `2026-11-13-test-hook.jpg` | Hook-clip electrical connection |

Photos capture a particular configuration, not definitive certification of safe wiring. Verify terminal labels, measured voltage and common-ground wiring against current hardware.
