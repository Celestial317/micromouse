# Micromouse: Autonomous Maze Solver

![Micromouse Robot](sample.jpeg)

## Authors
Soumya Sourav Das

---

## Overview
Micromouse is an autonomous robotic system designed to solve unknown mazes efficiently using real-time sensing, control algorithms, and path planning techniques. The system integrates embedded hardware with intelligent navigation algorithms to explore, learn, and execute optimal paths within constrained environments.

The robot operates in two phases: an exploration phase to understand the maze structure and a high-speed execution phase to traverse the shortest path.

---

## Key Features
- Real-time maze navigation using embedded systems
- Multi-sensor fusion with Time-of-Flight (ToF) sensors
- Shortest path computation using A* and flood-fill algorithms
- Reinforcement learning-based heuristic optimization
- Low-latency control using PID and Model Predictive Control (MPC)
- Multi-threaded execution using FreeRTOS

---

## Hardware Components
- ESP32 microcontroller (dual-core processing)
- N20 encoder motors with feedback control
- Time-of-Flight (VL53L0X) sensors for distance measurement
- Motor driver (L298N)
- Li-Po battery power system
- Custom chassis (two-level structure for sensor and control separation)

---

## System Architecture

1. **Sensor Layer**
	ToF sensors continuously measure wall distances and provide real-time environmental data.

2. **Localization and Mapping**
	The robot builds an internal maze representation using grid-based mapping and encoder feedback.

3. **Path Planning**
	- Flood-fill algorithm for global shortest path estimation
	- A* algorithm for dynamic decision-making
	- Heuristic tuning via reinforcement learning

4. **Control System**
	- PID controller for stable motion and alignment
	- Model Predictive Control (MPC) for trajectory correction
	- Encoder-based feedback for precise positioning

5. **Execution Layer**
	Multi-threaded tasks handle sensing, computation, and actuation concurrently using FreeRTOS.

---

## Operating Modes

### Learning Mode
The robot explores the maze, records wall distances, and constructs a grid-based representation. It updates heuristic values through repeated traversal and learning.

### Fast Run Mode
Using learned heuristics and precomputed paths, the robot executes the fastest route with optimized speed and minimal corrections.

---

## Methodology
The system combines:

- Graph-based path planning
- Reinforcement learning for heuristic optimization
- Real-time control systems (PID, MPC)
- Embedded multi-threading and interrupt handling

This hybrid approach ensures both accuracy and efficiency in navigation.

---

## Performance
- Turn Latency: ~180 ms
- Path Deviation: +/-5 mm
- Stable navigation across dynamic maze conditions
- Efficient convergence to optimal path within limited exploration runs

---

## Software Stack
- C/C++ for embedded programming
- FreeRTOS for task scheduling and concurrency
- Sensor drivers for ToF integration
- Custom control and navigation algorithms

---

## Repository Structure
```text
.
|- .git/
|- micromouse_presentation.pdf
|- motor.ino
|- Project Details.pdf
|- README.md
`- sample.jpeg
```

---

## Future Work
- Integration of SLAM-based navigation techniques
- Hardware optimization for higher speed traversal
- Improved reinforcement learning for adaptive heuristics
- Sensor fusion with additional modalities (IMU, vision)

---

## License
This project is intended for educational and research purposes. Licensing terms may be updated as the system evolves.

---

## Acknowledgements
Developed as part of embedded systems and robotics exploration, incorporating concepts from control systems, path planning, and real-time computing.