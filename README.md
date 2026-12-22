# RoboMEK RC car

I was originally just supposed to make the controller and get it talking to the car. By the end of my first semester at OsloMet I was also printing gears and trying to figure out why the car was ridiculously fast in the air and could barely move on the floor.

<p>
  <img src="photos/car.jpg" width="49%" alt="Assembled RC car with the steering linkage and rear drive exposed">
  <img src="photos/controller.jpg" width="49%" alt="The two joysticks in the finished printed controller">
</p>

## How it works

We were a group of four in RoboMEK. I used two ESP32-S3 boards and ESP-NOW. The left stick controls throttle and the right one steers. Both values go in the same packet.

The part I like most is the drivetrain. I mounted the motor sideways just in front of the rear axle. The small gear on the motor drives the big one, and a single printed hex shaft drives both rear wheels. The slot in the chassis lets the big gear sit below the deck.

<img src="photos/drivetrain.jpg" width="480" alt="Motor pinion meshing with the large gear on the printed rear axle">

## How far I got

I got steering, forward, reverse and the signal-loss cutoff working on the bench. I also got the car moving, but I never got it driving and steering reliably at the same time.

I thought I needed more torque, so I kept increasing the throttle limit. Then I measured **3.5–4 V at the ESC input** under load. The 2S pack itself read **4.7 V** when I checked it afterwards. That’s where I’d start before changing the gearing. I still don’t know if that explains the steering issue.

I’d replace the over-discharged pack with a protected one before running it again. I’d also move the wires away from the rear axle. The cable ties did a lot of work on this one.

## Code and measurements

- [Controller](firmware/transmitter/transmitter.ino) · joystick inputs and ESP-NOW
- [Car](firmware/receiver/receiver.ino) · steering, throttle ramp and failsafe
- [Build notes](docs/build.md) · pin assignments, measurements and tests
