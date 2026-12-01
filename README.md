# Romi Mobile Robot Lab

A collection of embedded robotics experiments using the Pololu Romi 32U4 differential-drive robot. This lab explores motor behavior, encoder-based distance measurement, differential-drive motion, and feedback control through progressive C++ implementations.

## Hardware & Tools

- **Robot:** Pololu Romi 32U4
- **Microcontroller:** ATmega32U4 (16 MHz)
- **Motors:** Two DC gearmotors with encoders
- **Wheel diameter:** 70 mm
- **Encoder resolution:** 1,440 counts per wheel revolution
- **Programming:** C++, Arduino framework, PlatformIO, VS Code

## Experiments

| Experiment | Description |
|---|---|
| [01 — Motor Characterization](01_motor_characterization/) | Evaluates motor response across different effort levels and identifies differences between the left and right motors. |
| [02 — Encoder Distance](02_encoder_distance/) | Converts encoder counts into wheel displacement and estimates the robot's center travel distance. |
| [03 — Differential Drive](03_differential_drive/) | Uses encoder feedback and differential-drive kinematics to execute predefined distances and rotations. |
| [04 — Feedback Control](04_feedback_control/) | Explores closed-loop motor control using distance and heading errors. *(In progress)* |

## Running the Code

Each experiment is organized as an independent PlatformIO project.

1. Clone the repository.
2. Open the desired experiment folder in VS Code.
3. Connect the Romi 32U4 to your computer using USB.
4. Build and upload the program using PlatformIO.
5. Open the serial monitor to view the output.
