# RoboMEK — Wireless RC Car (ESP32-S3)

> **Current status:** Wireless steering and bidirectional motor drive verified on bench; motor radio-loss failsafe now tested on bench.  
> **Last reported test:** 14 November 2026

A four-person RoboMEK student-team project to build a radio-controlled car. This repository documents the wireless controller/receiver, embedded firmware, wiring, soldering, electrical troubleshooting, verified tests and work still needed to make the vehicle drive.

The **handheld transmitter** reads two analog joysticks on an **ESP32-S3** and sends throttle/steering values to another ESP32-S3 using **ESP-NOW**. The **receiver** controls an **MG996R steering servo**, and now also drives a brushed ESC and **RS380 motor** in both directions.

This is a technical log of work actually performed, **not** a claim that the entire car is operational. The Arduino sketches reflect the most recent code reported working by the project member on 14 November 2026. No independent firmware compilation or electronics validation was done as part of creating this repository.

## Progress

| System | Status | Notes |
|---|---|---|
| Wireless ESP-NOW link | ✅ Verified | Transmitter and receiver exchange packets |
| Dual-joystick control | ✅ Verified | 12-bit ADC; normalized −100..100; ±10 dead zone |
| Data validation | ✅ Implemented | Packet size and control range checked |
| Signal-loss failsafe | ✅ Verified | 500 ms timeout resets inputs, steering returns to center |
| Steering servo | ✅ Verified on bench | MG996R follows right joystick; 45–135° command range |
| ESC and motor | ✅ Bench working | Bidirectional control, radio-loss failsafe, 25 µs/loop ramp, and tested neutral-to-arm interlock; no loaded measurements yet |
| Battery, power and BMS | 🟡 In progress | Benchtop supplies and USB used; battery integration not validated |
| Chassis and wheel linkage | ⬜ Pending | Mechanical installation and rolling tests remain |

## System architecture

```mermaid
flowchart LR
  J1[Left joystick: throttle Y] --> TX[ESP32-S3 transmitter]
  J2[Right joystick: steering X] --> TX
  TX -->|ESP-NOW: ControlData, 100 ms loop| RX[ESP32-S3 receiver]
  RX -->|GPIO13 PWM, VERIFIED| SV[MG996R servo]
  RX -->|GPIO14 ESC pulse, VERIFIED ON BENCH| ESC[Brushed ESC]
  ESC --> MOTOR[RS380 DC motor]
```

The transmitter and vehicle have **separate power sources** in operation. The receiver, ESC signal ground and servo power ground must share a common electrical reference.

## Hardware

- **Controller:** ESP32-S3 module on DSX063-1 breakout, two analog joysticks.
- **Receiver:** second ESP32-S3, FreeRTOS queue for latest received message.
- **Steering:** MG996R positional servo (independently powered 5–6 V, not from ESP32 3V3).
- **Drive:** RS380 brushed DC motor and 10 A continuous brushed ESC (15 A for <5 s; supplied specifications).
- **Prototyping:** Keysight EDU36311A triple-output benchtop supply, USB serial monitoring, soldered XT60 and detachable motor connectors.

**Latest transmitter joystick wiring** (supersedes older prototypes): LX=GPIO1, LY=GPIO2, RX=GPIO4, RY=GPIO5. Joysticks use 3V3 and GND. **Receiver:** servo signal GPIO13; ESC signal GPIO14 (bench-tested). The servo and receiver must share GND even if independently powered.

## Current working test

1. Review [hardware/wiring](docs/hardware-and-wiring.md) and [power and safety](docs/power-and-safety.md).
2. Install Arduino IDE, ESP32-S3 board support and the `ESP32Servo` library. Exact tested library versions have not been recorded.
3. Flash [transmitter](firmware/transmitter/transmitter.ino) and [receiver](firmware/receiver/receiver.ino).
4. Power the transmitter through an appropriate regulated 5V/VIN input and power joysticks from its 3V3 rail.
5. Keep the receiver USB-powered for a 115200-baud Serial Monitor/Plotter and power the servo from a separate suitable 5–6 V source. **Connect receiver GND to servo supply GND.**
6. Test free-moving servo (not connected to wheel linkage). Joystick center generates steering 0 and servo command 90°. Full travel requests 45–135°.
7. With motor physically secured, validate ESC neutral at 1500 µs and only then low-speed throttle; motor radio-loss stopping was reported working on 14 Nov; precise stop timing was not measured.
8. Verify servo failsafe by turning off transmitter; motor failsafe was also reported working on the bench; stop latency not measured.

The 14 November bench test used the user-reported shared 5 V servo/ESC supply. Do not assume that this validates startup currents, loaded driving, battery operation or all arming behavior.

## Repository guide

| File | Purpose |
|---|---|
| [ROADMAP.md](ROADMAP.md) | Upcoming milestones, acceptance criteria and priorities |
| [firmware/transmitter/](firmware/transmitter/) | ESP-NOW joystick transmitter (working snapshot) |
| [firmware/receiver/](firmware/receiver/) | ESP-NOW receiver with servo and failsafe (working snapshot) |
| [docs/project-history.md](docs/project-history.md) | Dated history from earliest available notes |
| [docs/esc-specifications.md](docs/esc-specifications.md) | Supplied ESC ratings and remaining electrical checks |
| [docs/hardware-and-wiring.md](docs/hardware-and-wiring.md) | Components, measurements, pin assignments and interconnects |
| [docs/communication-and-code.md](docs/communication-and-code.md) | Packet format, timing, queue, PWM and deadzone |
| [docs/power-and-safety.md](docs/power-and-safety.md) | Bench power and proposed vehicle power architecture |
| [docs/troubleshooting.md](docs/troubleshooting.md) | Failures, observations, fixes and lessons |
| [docs/test-log.md](docs/test-log.md) | Verified tests versus untested assumptions |
| [docs/esc-next-session.md](docs/esc-next-session.md) | Plan for first safe drive-motor test |
| [docs/media-index.md](docs/media-index.md) | Bench photo index (see local project archive for originals) |
| [LICENSE-NOTE.md](LICENSE-NOTE.md) | Collaboration, attribution and publication |

## Current engineering decisions and unknowns

- Firmware sends a struct containing `int steering; int throttle;`; each value is clamped by validation to the range −100..100, with 8-byte packet size on the ESP32.
- A queue of length one with `xQueueOverwrite` maintains the latest valid control command.
- **Neutral-to-arm interlock (14 Nov bench-tested):** receiver initializes disarmed and commands ESC neutral (1500 µs) after signal loss. It only arms again after a new throttle=0 packet, avoiding an automatic motor restart on reconnect with the stick held forward. The 25 µs-per-loop ramp applies during ordinary throttle control, not radio-loss neutral.
- Packet timeout is 500 ms. Servo return-to-center was tested; motor neutral on radio loss is commanded by the code and was reported working in a physical bench test on 14 Nov; stopping latency has not been measured.
- **ESC listing now identifies the 10 A variant:** 4.8–8.4 V input, 10 A continuous / 15 A (<5 s) peak, 6 V/1 A BEC. Exact neutral pulse/arming protocol and physical module identity still need confirmation. See [ESC specifications](docs/esc-specifications.md).
- **7.6 V nominal 2S battery is not necessarily safe for the ESC at full charge.** Confirm chemistry, maximum pack voltage and ESC absolute input limit before use.
- Receiver USB and external supply rails should not be paralleled without checking power-path isolation.
- The servo has only been tested loose on the bench; final steering linkage travel must be calibrated to avoid mechanical stall.

## Project context

A four-person RoboMEK group with a before-Christmas 2026 working-car target. The communication and controller work documented here was handled by the project member maintaining this repository; the broader mechanical/vehicle work is collaborative. The project is **private** until contributors agree on publishing shared work.

**Documentation status:** reconstructed from dated project notes, measured component dimensions, supplied working sketches, and reported bench tests. See the [test log](docs/test-log.md) for evidence and limitations.
