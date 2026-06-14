# Fire Fighter Robot

An Arduino-based autonomous and Bluetooth-controlled fire fighting robot. The robot uses IR flame sensors to detect fire in front, left, and right directions, and automatically navigates toward and extinguishes it using a water pump and servo-mounted nozzle. It can also be manually controlled via Bluetooth.

## Features

- **Auto Mode**: Continuously scans for fire using three IR flame sensors (front, left, right) and automatically moves toward and extinguishes detected flames.
- **Manual Mode**: Bluetooth control for forward, backward, left, right movement, stop, and pump on/off.
- **Pump Control**: Water pump activated via relay to spray water through a servo-controlled nozzle that sweeps to cover the fire area.
- **Motor Control**: 4-wheel drive using an L298N motor driver.

## Hardware Components

- Arduino UNO R2
- L298N Motor Driver Module
- HC-05 Bluetooth Module
- 3x IR Flame Sensors (Front, Left, Right)
- SG90 Micro Servo
- DC Water Pump with Relay Module
- 4x DC Geared Motors with Wheels
- 2x 18650 Li-ion Batteries (battery pack)

## Pin Configuration

| Function | Pin |
|---|---|
| Motor Enable A | 10 |
| Motor IN1 | 9 |
| Motor IN2 | 8 |
| Motor IN3 | 7 |
| Motor IN4 | 6 |
| Motor Enable B | 5 |
| IR Sensor Right | A0 |
| IR Sensor Front | A1 |
| IR Sensor Left | A2 |
| Servo | A4 |
| Pump | A5 |
| Bluetooth RX/TX | 2, 3 |

## Bluetooth Commands

| Command | Action |
|---|---|
| `A` | Switch to Auto Mode |
| `M` | Switch to Manual Mode |
| `F` | Move Forward (manual mode) |
| `B` | Move Backward (manual mode) |
| `L` | Turn Left (manual mode) |
| `R` | Turn Right (manual mode) |
| `S` | Stop (manual mode) |
| `P` | Pump ON |
| `O` | Pump OFF |

## Files

- `fire_fighter.ino` — Main Arduino sketch
- `images/` — Project photos, PCB layout, 3D view, and circuit schematic

## Images

### Robot Build
![Robot Photo](images/robot_photo.jpg)

### Circuit Schematic
![Circuit Schematic](images/circuit_schematic.png)

### PCB Layout
![PCB Layout](images/pcb_layout.png)

### PCB 3D View
![PCB 3D View](images/pcb_3d_view.png)

### System Diagram
![Fire Fighter Diagram](images/fire_fighter.png)

## How It Works

1. On startup, the servo is centered and the pump is turned off.
2. In **Auto Mode** (default), the robot reads values from the three IR flame sensors.
3. If a flame is detected nearby, the robot stops, activates the pump, and sweeps the servo-mounted nozzle to spray water across the fire.
4. If a flame is detected at a distance, the robot navigates toward it.
5. Bluetooth commands can switch between Auto and Manual modes, or directly control movement and the pump in Manual mode.
