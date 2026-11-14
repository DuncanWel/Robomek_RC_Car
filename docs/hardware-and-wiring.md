# Hardware inventory and wiring

## Components

| Part | Notes |
|---|---|
| 2× ESP32-S3 | TX MAC F8:5B:1B:91:81:7C; RX MAC F8:5B:1B:91:81:54 |
| DSX063-1 breakout | Screw-terminal carrier for ESP32 wiring |
| 2× analog joysticks | VCC, GND, VRx, VRy, optional button SW |
| MG996R servo | Positional steering servo; bench tested |
| RS380 brushed DC motor | Measured dimensions below; not yet power-tested through ESC |
| Brushed ESC | User-provided listing: 10 A continuous, 15 A peak under 5 s; 4.8–8.4 V input; 6 V 1 A BEC (module/arming details pending) |
| Battery | Described as nominal 7.6 V 2S; BMS issue, chemistry unclear |
| Keysight EDU36311A | Triple-output bench power supply |
| XT60 and removable motor connector | Soldered and heat-shrink insulated |

## Transmitter — latest working sketch

| ESP32-S3 connection | Purpose |
|---|---|
| 3V3 | Both joystick VCC |
| GND | Both joystick GND |
| GPIO1 | Left joystick VRx; currently unused by code |
| GPIO2 | Left joystick VRy = throttle |
| GPIO4 | Right joystick VRx = steering |
| GPIO5 | Right joystick VRy; currently unused by code |
| SW pins | Not connected |

**Important:** Older notes said right joystick X6 and Y7. The actual current working sketch declares X4 and Y5.

## Receiver — current state

| ESP32-S3 | Device |
|---|---|
| GPIO13 | Servo orange signal; verified operational |
| GPIO14 | ESC white signal lead; planned, not yet sending commands |
| GND | Connected to servo negative and ESC control ground |
| USB | Receiver powered via USB during Serial Monitor/Plotter tests |

### Servo (tested)

```text
ESP32 GPIO13 -------- servo orange / signal
External 5 V (+) ---- servo red / power
External 5 V (−) ---- servo brown / ground
                  \-- receiver ESP32 GND (REQUIRED)
```

Use regulated 5–6 V, with sufficient start/stall current headroom. Never power servo from 3V3 or GPIO. Servo 45–135° commanded motion on bench does **not** establish safe wheel-linkage angles.

### ESC (not yet tested)

```text
ESP32 GPIO14 -------- ESC white / signal
ESP32 GND ----------- ESC black / signal ground
ESC red ------------- DISCONNECTED; listed 6 V 1 A BEC must not feed USB-powered receiver
ESC power input ----- battery / qualified bench supply
ESC motor outputs --- RS380 via removable connector
```

Check actual ESC lead polarity rather than assuming generic color standards. **Motor current should never flow through ESP32 ground wiring.**

## RS380 measurements

| Feature | Measured value |
|---|---:|
| Motor body diameter | 28.75 mm |
| Body length | 43.6 mm |
| Shaft diameter | 2.35 mm |
| Shaft length | 13.25 mm |
| Mount-hole spacing | 16 mm |
| Mount-hole diameter | ~2 mm |

Recheck these during mechanical design.
