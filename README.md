# ESP32 Bluetooth-Controlled Four-Wheel Robotic Car

A four-wheel robotic car built using an ESP32 microcontroller, L298N motor driver and four DC geared motors. The robot is controlled wirelessly through the BLE Controller mobile application using Bluetooth Classic communication.

This project explores embedded systems, wireless communication, motor control and practical robotics development.

## Project Overview

This project involves the development of a four-wheel robotic car capable of receiving wireless movement commands from a mobile application.

The system uses the ESP32's built-in Bluetooth functionality to establish communication with a smartphone. Through the BLE Controller application, users can send commands to control the movement and speed of the robotic car.

The ESP32 processes the received commands and generates the appropriate control signals for the L298N motor driver, which drives the four DC motors.

The project demonstrates how microcontrollers, wireless communication and motor control systems can be integrated to develop a remotely operated robotic platform.

## Features

- Bluetooth Classic wireless communication.
- Mobile application-based robotic control.
- Forward and backward movement.
- Left and right directional control.
- Adjustable motor speed.
- Four-wheel robotic platform.
- ESP32-based embedded control.

## Hardware Components

| Component                  | Purpose                                          |
| -------------------------- | ------------------------------------------------ |
| ESP32 Development Board    | Main microcontroller and Bluetooth communication |
| L298N Motor Driver         | Controls the DC motors                           |
| Four DC Geared Motors      | Provides movement                                |
| Four-Wheel Robotic Chassis | Mechanical platform                              |
| Battery Power Supply       | Powers the robotic system                        |
| Connecting Wires           | Electrical connections                           |
| Smartphone                 | Wireless control interface                       |

## Software and Development Tools

- **Programming Language:** C++
- **Microcontroller:** ESP32
- **Development Environment:** Visual Studio Code
- **Build System:** PlatformIO
- **Communication:** Bluetooth Classic
- **Motor Driver:** L298N
- **Mobile Application:** BLE Controller

## Mobile Application

The robotic car is controlled using the **BLE Controller** mobile application.

The application provides a user interface for sending movement and speed-control commands to the ESP32.

**Important connection detail:**

Although the application is named BLE Controller, this project uses its **Bluetooth Classic mode**, not its standard BLE mode.

The BLE mode did not work with the current firmware implementation. Bluetooth Classic mode is therefore required to establish communication with the robotic car.

**Application:** BLE Controller

**Required connection mode:** Bluetooth Classic

## System Architecture

The robotic car follows this control architecture:

**Mobile Application → Bluetooth Classic → ESP32 → L298N Motor Driver → Four DC Motors**

### How It Works

1. The user opens the BLE Controller application on a smartphone.
2. The application establishes a Bluetooth Classic connection with the ESP32.
3. The user sends movement or speed-control commands through the application.
4. The ESP32 receives and processes the commands.
5. The ESP32 generates the appropriate motor control signals.
6. The L298N motor driver controls the four DC motors to execute the requested movement.

## Getting Started

### Prerequisites

Before setting up the project, ensure you have:

- Visual Studio Code installed.
- PlatformIO IDE extension installed.
- An ESP32 development board.
- The BLE Controller mobile application.
- The required hardware components.

### 1. Clone the Repository

```bash
git clone https://github.com/sakaxo/esp32-bluetooth-robotic-car.git
```

### 2. Open the Project

Open the cloned project folder in Visual Studio Code.

Ensure that PlatformIO is installed and properly configured.

### 3. Configure the ESP32

Connect the ESP32 development board to your computer.

Verify the board configuration and required dependencies in the PlatformIO project configuration file.

### 4. Build and Upload

Use PlatformIO to build the firmware and upload it to the ESP32.

### 5. Connect the Mobile Application

1. Power on the robotic car.
2. Open the BLE Controller application.
3. Select Bluetooth Classic mode.
4. Scan for and connect to the ESP32 using its configured Bluetooth device name.
5. Once connected, use the application controls to operate the robotic car.

**Note:** The Bluetooth device name must match the name configured in the firmware.

## Project Objective

The objective of this project is to explore practical embedded systems development through the integration of microcontrollers, wireless communication and motor control.

It also provides a foundation for further experimentation with mobile robotics and alternative remote-control technologies.

## Future Development

This project provides a foundation for exploring more advanced robotic capabilities.

Potential areas of further development include:

- Wi-Fi-based remote control using the ESP32.
- Camera integration for live video streaming.
- Remote robotic operation with visual feedback.
- Robotic positioning and localisation.
- Environmental sensing and awareness.
- Exploration of autonomous robotic capabilities.

These are proposed development directions and are not implemented features of the current version.

## Project Attribution

**Developed by Sebastian Akaxoxo**

This project is part of the practical robotics, engineering and technology development initiatives of **Xonovate Code Champions**.

Xonovate Code Champions focuses on hands-on learning, coding, robotics, engineering experimentation and creating opportunities for young people to explore and build practical technology solutions.

**Learn more about Xonovate Code Champions:**

[Official Website – Xonovate Code Champions](https://www.xonovatecodechampions.com/)

## Project Status

**Status:** Developed prototype.

Further experimentation, improvements and integration of additional robotic capabilities are ongoing.

## License

This project is available for educational and learning purposes. Please refer to the repository's license file for the applicable usage and distribution terms.
