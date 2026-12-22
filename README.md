# RoboMEK RC car

I built this RC car and its handheld controller myself during my first semester at OsloMet as part of RoboMEK. I started with the controller and the ESP-NOW link, then wrote the receiver firmware, printed and assembled the chassis, steering and drivetrain, and rebuilt the battery pack from scratch.

<p>
  <img src="photos/car.jpg" width="49%" alt="Assembled RC car with the steering linkage and rear drive exposed">
  <img src="photos/controller.jpg" width="49%" alt="The two joysticks in the finished printed controller">
</p>

## How it works

The controller and car each have an ESP32-S3. They communicate over ESP-NOW. The left stick controls throttle and the right one steers. Both values go in the same packet.

The part I like most is the drivetrain. I mounted the motor sideways just in front of the rear axle. The small gear on the motor drives the big one, and a single printed hex shaft drives both rear wheels. The slot in the chassis lets the big gear sit below the deck.

<img src="photos/drivetrain.jpg" width="480" alt="Motor pinion meshing with the large gear on the printed rear axle">

## Testing

On the bench I tested steering, forward and reverse. When I switched off the controller, the motor stopped and the steering centred.

The car struggled to pull away under its own weight. I measured **3.5–4 V at the ESC input** under load, and the 2S battery pack read **4.7 V** afterwards. I’d repeat the test with a protected replacement pack before deciding whether to change the gear ratio.

I also had trouble steering and accelerating at the same time. I haven’t confirmed whether the voltage drop caused that.

## Code and measurements

- [Controller](firmware/transmitter/transmitter.ino) · joystick inputs and ESP-NOW
- [Car](firmware/receiver/receiver.ino) · steering, throttle ramp and failsafe
- [Build notes](docs/build.md) · pin assignments, measurements and tests
