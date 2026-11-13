# Communication protocol and software design

## Transmitter

The transmitter firmware uses the ESP32-S3 ADC in 12-bit resolution (0–4095). It reads **right joystick X at GPIO4 for steering** and **left joystick Y at GPIO2 for throttle**. `map()` transforms each to −100..100, with a deadzone that sets absolute values ≤10 to zero.

It initializes `WiFi.mode(WIFI_STA)` and ESP-NOW, registers the receiver MAC `F8:5B:1B:91:81:54`, and sends one packet approximately every 100 ms. Encryption is disabled in the supplied sketch. Both ESP32 boards run at separate power sources, without a wired communication connection.

## Packet format

```cpp
struct ControlData {
    int steering;
    int throttle;
};
```

In the Arduino-ESP32 environment used, these are two 32-bit integers (8 bytes). Both devices must agree on layout. Current range checks are −100..100 for each. Consider fixed-width types and version fields in a future revision.

## Receiver

The ESP-NOW receive callback validates packet length and control ranges, then calls `xQueueOverwrite` to put the latest good packet into a FreeRTOS queue of length one. The `loop()` retrieves any new packet and updates `lastMsgReceived`. If time since last packet reaches **500 ms**, it sets both steering and throttle to zero.

Steering is currently implemented with `ESP32Servo`:
- Servo signal: **GPIO13**
- Command: `map(steering, -100, 100, 45, 135)`
- Servo centered at 90°
- Command updates every ~50 ms

The receiver prints throttle, steering and commanded angle at 115200 baud. Radio failsafe re-centers servo when the transmitter is powered off (verified).

## Pending motor implementation

ESC signal lead has been reported connected to **GPIO14**, but **current receiver firmware does not arm or drive ESC**. A motor failsafe is **not yet tested**; software resetting `throttle` to zero is insufficient until zero is explicitly translated into the ESC's verified neutral PWM command.

## Robustness ideas

- Check callback registration return codes; create the queue before registering receive callback.
- Log packet age / packet count without overloading Serial Plotter.
- Use fixed-width serialized fields and note Arduino core versions.
- Filter stick input if jitter occurs, but preserve dead zone.
- Ensure transmitter power interruptions do not cause unintended motor motion.
- Keep ESC arming separate from steering initialization and require a safe neutral state.
