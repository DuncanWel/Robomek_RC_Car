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
| 14 Nov | First bench demonstration recording | EVIDENCE | ~60 s video: one displayed CH1 reading ~4.999 V, 1.368 A, 6.841 W; a sample, not current peak. |
| 14 Nov | Second closer fixed-mounted video | EVIDENCE / POWER LIMIT OBSERVED | 33.76 s; motor and servo clamped. At ~4 s CH1 ~4.999 V/0.017 A; at ~20 s ~4.999 V/1.286 A; at ~28 s **4.054 V / 5.000 A** with current limit set 5 A, indicating voltage sag and current limit. Load distribution unknown. |
| 14 Nov | Motor/ESC current-limit test without servo on same PSU output | OBSERVED (user-reported) | ESC + RS380 circuit still reaches CH1 5 A current limit with servo removed from that supply output. Therefore the shared servo load is not required to produce the 5 A event. Duration and throttle condition not yet characterized. |
| 14 Nov | Characterized 5 A current-limit triggering condition | USER-REPORTED | ESC + motor hits 5 A briefly when commanded immediately from rest to maximum throttle or suddenly reversing direction; gradual throttle changes do **not** hit the limit. Indicates transient acceleration/reversal demand rather than evidence of sustained 5 A draw. Unconstrained peak current unknown because supply current limits at 5 A. |
| Pending | Quantify startup/reversing current and steady draw | OPEN | Record time/current with properly rated equipment; watch for sag below ESC 4.8 V minimum. |
| Pending | Throttle slew limiter and reversal interlock | PLANNED | Gradual command ramp and a neutral passage on reversal; radio-loss stop must bypass ramp. |

| 14 Nov | 25 µs/50 ms throttle-ramp firmware and Test 3 video | USER-REPORTED / VIDEO REVIEW | User increased slew rate from 10 to 25 µs per loop due to sluggish response. 33.87 s video reviewed; sampled supply display held approx 4.999 V with sampled currents up to 2.300 A. No 5 A CC event seen in ~1 s sampled frames, but sub-second spikes cannot be ruled out. Motor failsafe code forces 1500 µs upon radio timeout. |

| 14 Nov | Manual CV/CC monitoring with 25 µs ramp | PASS (user observation) | With Keysight channel set to 5 V / 5 A, user reports no observed CC indication and no displayed voltage below 4.9 V during manual test. Display sampling cannot rule out short transients; mechanical driving load not yet tested. |

| 14 Nov | Neutral-to-arm interlock and reconnection behavior | PASS (user-reported) | Latest receiver firmware initializes disarmed; requires fresh throttle=0 packet to arm; disarms and commands 1500 µs on 500 ms radio timeout; reconnection with held throttle stays disarmed until neutral; 25 µs/loop ramp continues for ordinary control. User reports all tests working. Actual stop latency remains unmeasured. |

| 14 Nov | Unexpected servo motion at 6 V | USER-REPORTED | Steering servo moved in response to throttle transitions near neutral when bench supply was set to 6 V, but not at 5 V. Cause not yet isolated. Possibilities include shared-supply/ground disturbances or PWM/signal interference under changed motor operating conditions; 6 V is not inherently above MG996R nominal operating voltage. |

| 14 Nov | 6 V ESC-off isolation test | PASS (user observation) | Servo did not move when joystick throttle was changed at 6 V with ESC power off. Unexpected servo motion had occurred at 6 V with powered ESC/motor; causation narrowed to powered motor branch, exact coupling undetermined. |

| 14 Nov | Separate CH1/CH2 supply test | PASS (user-reported) | ESC/RS380 supplied from CH1 at 6 V (5 A max); MG996R from CH2 at 5 V (1 A max), ESP32 signal grounds shared. Both operated simultaneously without reported servo twitching, voltage below 4.9 V or CC indication. Bench/no loaded steering only; CH2 1 A may be insufficient at servo stall. |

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
