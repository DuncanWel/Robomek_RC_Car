# Troubleshooting notes and lessons learned

## MG996R moved randomly despite correct serial values — 13 Nov

**Symptom:** ESP-NOW reception and `servoAngle` printed correct values, including 90° when steering=0, but servo twitched/moved randomly, ignoring joystick. A constant `myServo.write(90)` did not cure it.

**Root cause (confirmed):** The independently powered MG996R and USB-powered ESP32 receiver had **no common ground**. PWM voltage requires a shared reference.

**Fix:** Connect external servo supply negative/brown wire return to ESP32 receiver GND, keeping servo red on separate regulated 5 V and orange on GPIO13. Servo then followed joystick; failsafe recenter was tested successfully.

**Lesson:** Validate signal, supply and return together rather than assuming correct software output means a valid signal at the load.

## Receiver values temporarily stopped updating after servo addition

A connection was corrected and live throttle/steering values returned in Serial Plotter. The exact offending lead was not separately identified, so do not ascribe this symptom definitively to a particular software or hardware bug. A printout continuously showing zeros suggests invalid/no packets or failsafe; serial output stopping entirely suggests different causes such as reset/crash.

## Joystick jumpers fell out

Transmitter had to be rewired. Current working sketch has left X1, left Y2, right X4, right Y5; 3V3 and common ground for joystick modules. Older notes referencing right X6/Y7 are superseded.

**Follow-up:** use strain relief, stable terminations, proper connector harness and permanent mounting for mobile controller.

## Bench clips and breakout

Large hook-grippers were difficult to attach reliably to ESP32 headers. Use breakout screw terminals and insulated pigtail leads. Power down before moving any wires, verify exact rail/pin labels, and avoid shorting adjacent pins.

## BEC/ESC power uncertainty

The 30 A ESC motor rating does not establish whether it provides enough regulated BEC current for the MG996R. Treat the ESC red receiver lead as an **unverified BEC output**, keep disconnected until checked with verified specs.

## Battery/ESC input uncertainty

A nominal 7.6 V pack can have a substantially higher full-charge voltage. Verify exact chemistry/charger voltage and ESC maximum input before connecting battery. Do not assume earlier generic “4–8 V ESC” figures apply to this particular ESC.

## Working baseline

13 Nov: USB-powered receiver + externally powered servo with **shared ground**; GPIO13 steering, physical ESC signal GPIO14; ESP-NOW receives and steers; transmitter shutdown triggers 500 ms centering.

## Servo twitches near throttle neutral at 6 V (14 November 2026)

- **Reported:** With the same receiver steering and throttle code, unexpected servo motion appeared when the bench supply was at 6 V, particularly during throttle changes near 1500 µs neutral. The problem did not appear when supply was at 5 V.
- **Not established:** Whether servo and ESC were on the exact same supply branch in this comparison, whether steering telemetry stayed at zero, or whether the cause was rail/ground transient noise versus signal interference.
- **Interpretation:** MG996R is ordinarily designed for ~4.8–6 V, so do not assume 6 V itself is an overvoltage fault. Higher motor speed/current and common-impedance ground or power disturbances are candidates.
- **Next diagnostic:** Keep known-working 5 V arrangement; if further tests are necessary, hold steering at 90° in firmware and separately measure rail behavior and wiring while changing only one factor at a time. Use a suitable independent regulated servo supply and common grounds in final design. Do not increase a rail feeding the ESP32 beyond its board ratings.

- **Isolation follow-up (14 Nov):** With the supply still at 6 V but the ESC powered off, user reports the servo does **not** move when throttle is changed. This narrows the symptom to a powered ESC/motor interaction, rather than 6 V alone; it does not distinguish supply droop, ground noise, or radiated/conducted interference. Separate appropriately rated servo/motor power while sharing signal GND for a controlled comparison; never run motor current through ESP32 ground.

- **Separate-supply confirmation (14 Nov):** CH1 6 V to ESC/RS380; CH2 5 V to MG996R; control grounds common. User reports simultaneous motor and steering operation **without unexpected servo movement**. This strongly supports shared power/return coupling as the source of the earlier symptom, though exact noise path has not been measured. CH2 1 A limit remains inadequate as a guaranteed rating for loaded steering.
