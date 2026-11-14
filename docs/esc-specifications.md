# Brushed ESC — supplied specifications (14 November 2026)

**Product description supplied by project member:** “10A20A30A Universal Brushed Bidirectional ESC For RC Cars”. The supplied figures identify the **10 A variant**, not the 30 A variant.

| Property | Supplied value |
|---|---|
| Input voltage | 4.8–8.4 V |
| Input type | PPM (RC pulse control) |
| Battery | Lithium 2S or NiMH/NiCd 4–7 cells |
| PWM | 8K (listing value; likely internal switching, **not** GPIO signal timing) |
| BEC output | 6 V, **1 A** |
| Drive frequency | 2 kHz (motor-side switching; **not** necessarily RC control signal rate) |
| Motor current | 10 A continuous |
| Peak motor current | 15 A for less than 5 s |
| Dimensions | 25 × 23 × 5 mm (user-supplied variant; other listings may differ) |
| Weight | 12 g |

**External corroboration:** Other product listings for similarly described 10 A bidirectional brushed ESC variants show a 4.8–8.4 V input, 6 V/1 A BEC, 10 A continuous and 15 A short peak, but appearance/manufacturer can vary. See https://leeselectronic.com/en/product/18708-brushed-esc-electronic-speed-controller-with-brake.html . This does **not** establish that the supplied listing is a manufacturer's manual for the exact module.

## Practical implications

- **7.6 V** regulated bench input is within the supplied range, **provided no other 5 V electronics are on that output**.
- The supplied **8.4 V maximum** is consistent with a standard fully charged 2S LiPo (2 × 4.2 V). **Do not assume safety for 2S LiHV** at 8.7 V or any pack with a higher maximum voltage.
- **6 V 1 A BEC** should not be relied upon to power the MG996R steering servo; keep independent servo power and shared signal ground.
- **10 A continuous / 15 A peak** apply to motor current path, not the ESC's receiver/BEC leads.
- The PPM description generally means a servo-style RC command waveform. The **exact** neutral pulse width, input frequency, arming and reverse behavior were **not provided** and should be verified before powering motor.

## Pin/wiring plan (not yet drive-tested)

| ESC lead | Intended connection |
|---|---|
| White signal | Receiver ESP32-S3 **GPIO14** |
| Black signal ground | Receiver ESP32 **GND** |
| Red BEC output | **Insulate / leave disconnected** from USB-powered receiver; 6 V is not a normal USB 5 V input |
| Main ESC + and − | Separate qualifying 4.8–8.4 V power supply |
| Motor output leads | RS380 brushed motor through soldered detachable connector |

**Validation outstanding:** actual module labels and connector polarity, 2S pack chemistry, exact receiver pulse/arming behavior, no-load motor power-up and current limit, power rails and shared ground.
