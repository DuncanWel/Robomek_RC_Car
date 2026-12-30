# Build notes

## Wiring

| Board | GPIO | Connection |
| --- | --- | --- |
| Controller | 2 | Left joystick Y, throttle |
| Controller | 4 | Right joystick X, steering |
| Car | 13 | MG996R signal |
| Car | 14 | Brushed ESC signal, RS380 motor |

Both joysticks run off 3.3 V. On the car I powered the MG996R from the receiver ESP32-S3’s `3V3` pin. GPIO13 carries the steering signal. The receiver, servo supply and ESC signal share ground. I left the red BEC lead disconnected.

That put the servo below [TowerPro’s 4.8–6.6 V operating range](https://towerpro.com.tw/product/mg996R/). I’d use a separate regulated 5 V supply rated for the servo’s peak current before testing again.

## Firmware

I used the Arduino ESP32 core and ESP32Servo on the receiver. The current sketches use the Arduino ESP32 3.x receive-callback API; install a compatible ESP32Servo release. The original exact library versions weren’t recorded.

The transmitter sends two signed 32-bit integers (steering, then throttle) from −100 to 100 roughly every 100 ms. The receiver checks the sender MAC, packet size and command range before accepting a packet. MAC filtering prevents accidental cross-control; it is not cryptographic authentication.

Enter the receiver’s station MAC in `receiverMAC` in the controller sketch and the controller’s station MAC in `transmitterMAC` in the car sketch. Both now use zero-byte placeholders until configured. Each board prints its own station MAC at 115200 baud after entering Wi-Fi station mode. Joystick minimum, centre and maximum ADC values can be adjusted separately in the transmitter sketch if calibration is needed.

The December sketch centres the steering at 90° and commands 75° to 120°. I gave it more travel on the right because it barely turned that way. Those angles are at the servo horn.

Throttle has to stay centred for 400 ms to arm. The December sketch ramped the ESC command by 30 µs per 20 ms loop. The publication revision uses an elapsed-time ramp of up to 1500 µs/s, with limits of 1150 and 1850 µs. After 500 ms without a valid packet the receiver centres the steering, sends 1500 µs and disarms. The publication revision has not yet been retested on the physical car.

## What I tested

- **November.** The servo kept moving even with a fixed 90° command. Connecting the grounds sorted that out. I tested both motor directions and switched the controller off to check the failsafe. The motor stopped and the steering centred. I tested those on the earlier bench sketch.
- **December.** With the receiver and servo on the 5 V bench supply I saw about 0.03 A at idle and up to 0.75 A while steering. On the car I had brownout resets and swapped the receiver.
- **First race.** I drove the car with the original race settings. After the race I raised the throttle limit in the receiver firmware. The car then struggled to pull away and I couldn’t reliably steer and accelerate together. I measured 3.5–4 V at the ESC input under load.

I removed the BMS during troubleshooting. The pack later measured 4.7 V across both cells. Keep that pack disconnected and don’t recharge it. I’d repeat the combined test with a protected supply and compare the ESC input and servo rail while logging both stick values at 115200 baud.

## Controller dimensions

These are the measurements I used for the enclosure, in millimetres. The joystick hole gaps were measured between the inside edges, so I added the hole diameter to get the centre spacing.

### Joystick modules (2×)

| Feature | Measurement |
|---|---:|
| PCB/module depth | 26.15 |
| PCB/module length | 34.25 |
| Length including terminals | 40 |
| Total height | 30.4 |
| Mounting-hole diameter | 3 |
| Hole gap, inside edge to inside edge, depth direction | 17.5 |
| Hole gap, inside edge to inside edge, length direction | 23.45 |
| **Calculated centre spacing**, depth direction | **20.5** |
| **Calculated centre spacing**, length direction | **26.45** |

### ESP32-S3-WROOM-1 development board (without screw-terminal expansion board)

| Feature | Measurement |
|---|---:|
| Depth / width | 28.15 |
| Length including USB-C overhang | 63.95 |
| Length excluding USB-C overhang | 62.83 |
| Overall height | 12.88 |
| Height excluding header pins | 4.75 |
| Mounting holes | None |
