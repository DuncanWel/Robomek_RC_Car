# Handheld controller — CAD measurements and design plan

Measurements supplied by project member on 2026-11-14, taken from the **actual hardware**. Dimensions in mm. Treat these as measured reference values, not a verified CAD tolerance model.

## Joystick modules (2×)

| Feature | Measurement |
|---|---:|
| PCB/module depth | 26.15 |
| PCB/module length | 34.25 |
| Length including terminals | 40 |
| Total height | 30.4 |
| Mounting-hole diameter | 3 |
| Hole gap, inside edge to inside edge, depth direction | 17.5 |
| Hole gap, inside edge to inside edge, length direction | 23.45 |
| **Calculated center spacing**, depth direction | **20.5** |
| **Calculated center spacing**, length direction | **26.45** |

For two equal 3 mm circular mounting holes, center-to-center spacing equals the *inner-edge gap plus 3 mm*. The calculated mounting-hole centers are therefore **20.5 mm (depth) × 26.45 mm (length)**, provided these distances were measured between corresponding holes. Verify hole count, orientation, and PCB edge offsets before placing CAD bosses. Inspect actual stick sweep and height above panel.

## ESP32-S3-WROOM-1 development board (without screw-terminal expansion board)

| Feature | Measurement |
|---|---:|
| Depth / width | 28.15 |
| Length including USB-C overhang | 63.95 |
| Length excluding USB-C overhang | 62.83 |
| Overall height | 12.88 |
| Height excluding header pins | 4.75 |
| Mounting holes | None |

Note: dimensions correspond to the *physical dev board*, not the WROOM RF module alone. Provide USB-C access, adequate Wi-Fi antenna clearance, a removable cradle or printed retaining bracket; do not squeeze the PCB or load components.

## Initial concept (not a finalized mechanical design)

- Two-handed PlayStation-style shell; left stick throttle, right stick steering.
- Bare ESP32 dev board inside to reduce bulk; expansion/screw-terminal board can be relocated to the receiver if team chooses.
- Start ergonomic CAD exploration near 175 mm overall width, 115 mm overall height with grips, 38–42 mm body depth, and approximately 95 mm joystick centers. Verify by fit test; these are design guesses, NOT measured part dimensions.
- Provisional 2.5 mm shell walls; 1–1.5 mm lateral joystick PCB clearance; final clearances determined by print fit.
- Front and removable rear halves; joystick PCBs mount to posts using 3 mm holes; printed ESP32 cradle plus removable retainer; keep USB and antenna unobstructed.
- Prototype individual joystick mounting ring and ESP32 cradle first; print ergonomic shell mockup before finalizing.

## Missing measurements / follow-up

- Confirm hole count and that 17.5 × 23.45 mm are inside-edge gaps between corresponding 3 mm holes; check the 20.5 × 26.45 mm calculated center spacing against physical module.
- PCB edge-to-hole offsets and terminal direction.
- Joystick shaft/thumbcap diameter, top-of-PCB-to-thumbcap height, and maximum sweep envelope.
- Actual development-board header pin/antenna/USB connector locations; confirm where USB projects.
- Battery size, switch size and charging design only if user elects to make transmitter wireless-powered.
