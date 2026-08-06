# Teleoperated 5-DOF Tendon-Driven Robotic Hand

Built solo in 10 days. A wearable potentiometer exoskeleton glove mirrors five
fingers in real time onto a tendon-driven robotic hand — full joint-space
teleoperation, no inverse kinematics.

Portfolio: [awais-patel.vercel.app](https://awais-patel.vercel.app)

## System Architecture

Two ESP32 boards communicate over wired UART (Serial2, GPIO16/17):

- **Glove-side (transmitter):** reads five potentiometers, one per finger,
  streams raw ADC values as a comma-separated line.
- **Hand-side (receiver):** parses the incoming line, maps each finger's raw
  range to a 0–180° servo angle, and drives five servos actuating tendon-driven
  fingers with passive elastic return.

Wired UART was chosen over Bluetooth after diagnosing recurring brownouts
traced to BLE radio inrush current on the ESP32's onboard regulator.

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

Each finger's raw potentiometer range was calibrated using full-fist
open/close sweeps rather than isolated single-finger motion, so the mapped
range matches the actual demo motion (notably, the thumb's usable ROM is
narrower in a full-fist grip than in isolated movement).

Ring and pinky ranges were subsequently trimmed inward from their initial
calibration (`ringMax` 1910→1650, `pinkyMax` 1950→1750) to compensate for the
elastic return not fully winning against tendon tension at the true mechanical
endpoint — a mechanical/geometry constraint, not a sensing or firmware issue.

## Mechanical Design

- Tendon-driven fingers with passive elastic return, routed through printed
  channels in the fingers and palm — chosen over a geared/direct-linkage
  approach to avoid tight-tolerance mating parts at this print scale.
- Exoskeleton uses a shaft-fixed, body-slides-in-slot potentiometer mount: the
  pot shaft stays fixed to the glove while the pot body rides freely in a
  slot, tracking the joint's actual center of rotation (which migrates
  slightly through flexion) instead of forcing rotation around a fixed pivot.

## Known Limitations / Build Notes

- Ring and pinky pots were originally down due to a hardware short on the
  glove side — resoldered and confirmed fixed; all five joints now stream
  live.
- Elastic-return tuning on ring/pinky is a mechanical constraint, not fully
  eliminated by the current calibration trim — documented above rather than
  hidden.

## ROS2 Integration

A host-side `rclpy` bridge node (not included in this repo yet) reads the
serial stream and republishes it as `sensor_msgs/JointState` on
`/hand/joint_states`, chosen over onboard micro-ROS to keep the ESP32's
limited resources dedicated to the real-time sensing/actuation loop.

## Repo Structure

```
firmware/
  glove_transmitter/   ESP32 sketch — reads pots, sends over UART
  hand_receiver/        ESP32 sketch — receives, maps, drives servos
docs/                   wiring notes, photos
```
