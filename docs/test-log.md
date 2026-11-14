# Verification and test log

“PASS” here means **reported and observed by project member**, not independently bench-tested for this repository.

| Date | Test | Result | Notes |
|---|---|---|---|
| 21–25 Oct | ESP-NOW transmitter and receiver initialized | PASS | Both displayed Ready |
| 24–25 Oct | Values transmitted / receiver updates | PASS | Steering and throttle values changed |
| 24–25 Oct | Communication-loss failsafe in software | PASS | 500 ms zero-value timeout |
| 24–27 Oct | XT60 and motor connector soldering | COMPLETE | No loaded motor test |
| 13 Nov | Serial Plotter live receiver input | PASS | Joystick values changed |
| 13 Nov | Steering-to-angle mapping | PASS | Steering 0 -> angle 90 |
| 13 Nov | Servo with fixed 90 command before common-ground fix | FAIL | Random movement persisted |
| 13 Nov | Shared servo-supply / receiver GND | PASS | Servo followed joystick |
| 13 Nov | Wireless steering | PASS | 45–135° command span |
| 13 Nov | Transmitter switched off | PASS | Servo recenters on 500 ms failsafe |
| 14 Nov | ESC responds to receiver GPIO14 commands | PASS | 50 Hz pulses, 1000–2000 µs commanded range; exact arm timing not separately documented |
| 14 Nov | RS380 rotates in both directions | PASS | Joystick throttle drives both directions; servo simultaneously operational on shared power output |
| 14 Nov | Motor control radio failsafe | PASS (user-reported) | Motor stops on wireless signal loss. Firmware timeout 500 ms; actual physical stop time was not measured. |
| Pending | Motor stop latency and center-to-stop behavior under load | NOT MEASURED | Repeat when mounted and power system integrated |
| 14 Nov | Shared servo and ESC supply | OBSERVED | User reports same bench output because alternate channels limited to 1 A; voltage droop and peaks not measured |
| Pending | Battery/BMS and untethered power | NOT TESTED | Safety review first |
| Pending | Installed servo steering linkage | NOT TESTED | Mechanical limits unknown |

| 14 Nov | Bench demo video reviewed | EVIDENCE | ~60 s recording shows assembled bench test. One frame around 45 s shows CH1 ~4.999 V, 1.368 A, 6.841 W; one reading only, not motor peak. Video not yet uploaded to repository. |

## Future test record template

```text
Date / operator:
Firmware commit / Arduino core / library versions:
Wiring and supply (voltage, current limit, measured peaks):
Expected behavior:
Actual results:
Pass / fail and corrective action:
Photos/video:
```
