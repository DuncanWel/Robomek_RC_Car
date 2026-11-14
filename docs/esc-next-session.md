# ESC and RS380 motor — completed bench integration and remaining validation

**Bench milestone completed 14 November 2026:** left joystick drives RS380 motor both directions through ESC on GPIO14 while MG996R servo on GPIO13 continues working. Motor stop on radio loss was also reported working. Exact stopping time and loaded operation are not measured.

## Preflight

- [ ] Preserve present working firmware as a commit before experimenting.
- [ ] Identify the exact brushed ESC model and manufacturer specifications: voltage, max input voltage, BEC, signal connector, neutral pulse, arming and reverse behavior.
- [ ] Confirm 2S pack chemistry and full-charge voltage before connecting battery.
- [ ] Check XT60 and motor connector polarity, solder joints, insulation, shorts, strain relief with all power off.
- [ ] Verify receiver GPIO14 → ESC white signal and receiver GND → ESC black signal ground. Insulate unused ESC red lead pending BEC verification.
- [ ] Secure the RS380 against rotation/rolling and avoid anything contacting motor shaft/wheels.
- [ ] Establish an accessible disconnect / emergency-stop procedure.

## Software design

1. Keep ESP-NOW, the verified 500 ms timeout and servo on GPIO13 unchanged.
2. Read ESC's actual control requirements. If it uses servo-style PWM, create an independently controlled output for GPIO14; do not assume arbitrary duty cycle or timings.
3. Initialize output to a documented **neutral** command before ESC arming, and inhibit throttle during startup.
4. Map normalized `throttle` values −100..100 to manufacturer-supported bounded forward/neutral/reverse values. Avoid large steps in output.
5. On radio loss send explicit **neutral PWM**; setting `throttle=0` alone is not sufficient until the ESC actually receives a stop command.
6. Start at very low commanded speed with motor unloaded. Monitor supply voltage, current limiting, heat, and unexpected direction.
7. Verify simultaneous steering and throttle don't interfere through shared timer/PWM resources or power droop.

## Test acceptance

- [ ] ESC powers and arms safely while sending neutral.
- [ ] Joystick forward results in small reproducible forward movement.
- [ ] Center joystick stops motor.
- [ ] Reverse/active braking tested only after confirming ESC's design.
- [x] Turning transmitter off stops motor (user-reported bench test). Servo recenter was tested previously; timing of motor stop not measured.
- [ ] Measure and document motor-stop time and verify behavior under realistic mechanical load.
- [ ] Receiver stays online (no brownout); supplies and motor do not overheat.
- [ ] Measurements, wiring changes, version numbers, and evidence recorded.

**Do not** use the ESP32 GPIO/3V3 to power the ESC motor or servo, and don't connect the BEC to the receiver USB's 5 V rail without a deliberate power-path design.
