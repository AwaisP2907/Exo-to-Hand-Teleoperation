# Teleoperated 5-DOF Tendon-Driven Robotic Hand

A tendon-driven robotic hand teleoperated by a custom potentiometer
exoskeleton glove. Five fingers, independent joint-space control, no inverse
kinematics. The hand mirrors the glove's motion directly, joint for joint.

The firmware here is simple. Most of the actual complexity in this project
is mechanical: tendon routing, joint geometry, and calibrating around the
hand's real range of motion under load.

Photos, demo video, build writeup: [awais-patel.vercel.app](https://awais-patel.vercel.app)

## How It Works

Two ESP32 boards, one on the glove and one on the hand, communicate over
wired UART.

- **Glove (transmitter):** reads five potentiometers, one per finger, and
  streams the raw values as a single comma-separated line.
- **Hand (receiver):** parses that line, maps each finger's raw range onto a
  0 to 180 degree servo angle, and drives five servos actuating tendon-driven
  fingers with passive elastic return.

Wired UART was chosen over Bluetooth after BLE radio inrush current was found
browning out the ESP32's onboard regulator under load.

## Pin Mapping

| Finger | Pot Pin (glove) | Servo Pin (hand) | Direction |
|--------|------------------|-------------------|-----------|
| Thumb  | GPIO34 (ADC1)    | 22                | Reversed  |
| Index  | GPIO35 (ADC1)    | 21                | Reversed  |
| Middle | GPIO32 (ADC1)    | 19                | Normal    |
| Ring   | GPIO33 (ADC1)    | 18                | Normal    |
| Pinky  | GPIO25 (ADC2)*   | 5                 | Normal    |

\* GPIO25 is ADC2, which becomes unreliable when the ESP32's WiFi/BT radio is
active. Not an issue here since the link is wired UART, not wireless.

## Calibration

Each finger's raw potentiometer range is calibrated from full-fist open/close
sweeps rather than isolated single-finger motion, so the mapped range matches
the hand's actual grip motion rather than each finger's theoretical max
range. The thumb, for example, has a noticeably narrower usable range as
part of a full grip than moving on its own.

Ring and pinky are calibrated to a slightly tighter range than their raw
sweep. Under full grip tension, the tendon pull on those two fingers
slightly outpaces what the passive elastic return can fully overcome at the
true mechanical endpoint. It's a geometry and tensioning tradeoff, not a
sensing issue, so the range is narrowed to keep motion clean and repeatable.

## Mechanical Design

- Tendon-driven fingers with passive elastic return, routed through printed
  channels in the fingers and palm. Chosen over a geared or direct-linkage
  approach to avoid tight-tolerance mating parts at this print scale.
- Exoskeleton uses a shaft-fixed, body-slides-in-slot potentiometer mount.
  The pot shaft stays fixed to the glove while the pot body rides freely in
  a slot, tracking the joint's actual center of rotation, which migrates
  slightly through flexion, instead of forcing rotation around a fixed
  pivot.

## ROS2 Integration

A host-side rclpy bridge reads the serial stream and republishes it as
sensor_msgs/JointState on /hand/joint_states. This runs on the host machine
rather than onboard the ESP32 via micro-ROS, keeping the board's limited
resources dedicated to the real-time sensing and actuation loop. All five
joints stream live.

## Notes

- URDF/RViz visualization of the live joint states is a planned next step.
- Ring and pinky pot connections had a hardware short on the glove side
  early on, since resoldered and confirmed fixed. All five joints stream
  live.

## Repo Structure

```
firmware/
  glove_transmitter/   ESP32 sketch, reads pots and sends over UART
  hand_receiver/        ESP32 sketch, receives, maps, and drives servos
```
