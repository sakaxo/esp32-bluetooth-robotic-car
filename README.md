# 4WD Bluetooth-Controlled Robotic Car

An ESP32-based four-wheel-drive robotic car controlled wirelessly through Bluetooth Classic. The project features directional movement, seven selectable motor speed levels and an L298N motor driver.

Developed under **Xonovate Code Champions** as a practical robotics and embedded systems project.

## 1. Project Overview

The 4WD Bluetooth-Controlled Robotic Car demonstrates how a microcontroller, motor driver and wireless communication can be integrated to build a remotely controlled robotic vehicle.

The ESP32 handles Bluetooth communication and motor-control operations. A compatible mobile application sends commands to the ESP32, which processes them and controls four DC motors through an L298N motor driver.

The project uses **Bluetooth Classic**, not Bluetooth Low Energy (BLE).

## 2. Project Demonstration

Watch the 4WD Bluetooth-Controlled Robotic Car in action.

[![4WD Bluetooth-Controlled Robotic Car Demonstration](https://img.youtube.com/vi/H0EFn_60p7Q/0.jpg)](https://www.youtube.com/shorts/H0EFn_60p7Q)

**[Watch the project demonstration on YouTube](https://www.youtube.com/shorts/H0EFn_60p7Q)**

## 3. Features

- Wireless control using Bluetooth Classic.
- ESP32-based control system.
- Four-wheel-drive motor configuration.
- Forward and backward movement.
- Left and right directional movement.
- Stop command.
- Seven selectable motor speed levels.
- Automatic stopping when the Bluetooth connection is lost while the car is moving.
- Command timeout protection when movement commands are no longer received.
- Serial Monitor output for observing received commands and system messages.

## 4. Hardware Components

| Component                      | Purpose                                          |
| ------------------------------ | ------------------------------------------------ |
| ESP32 DevKit V1                | Main microcontroller and Bluetooth communication |
| L298N motor driver             | Controls motor direction and speed               |
| 4 DC geared motors             | Provide vehicle movement                         |
| 4WD robotic car chassis        | Mechanical platform                              |
| Bluetooth-enabled mobile phone | Sends wireless control commands                  |
| Battery/power supply           | Supplies power to the system                     |
| Jumper wires                   | Electrical connections                           |

## 5. Hardware Configuration

### 5.1 ESP32 and L298N Pin Connections

The following pin assignments are used in the project firmware.

| L298N Pin | ESP32 GPIO | Function                        |
| --------- | ---------: | ------------------------------- |
| ENA       |         25 | Left motor group speed control  |
| IN1       |         26 | Left motor group direction      |
| IN2       |         27 | Left motor group direction      |
| ENB       |         33 | Right motor group speed control |
| IN3       |         14 | Right motor group direction     |
| IN4       |         13 | Right motor group direction     |

### 5.2 Motor Group Arrangement

The four DC motors are arranged into two groups.

**Left motor group**

- Front-left motor.
- Rear-left motor.
- Both connected to the first L298N output channel.

**Right motor group**

- Front-right motor.
- Rear-right motor.
- Both connected to the second L298N output channel.

Both motors on the same side must rotate in the same physical direction when tested.

If one motor rotates opposite to the other motor on its side, disconnect the power supply and reverse the two wires of the affected motor.

After confirming the individual motor groups, test the complete vehicle to verify forward, backward, left and right movement.

If the vehicle moves in the opposite direction to the expected command, check the motor wiring and direction configuration.

**Electrical consideration:** Connecting two motors in parallel to one L298N output channel increases the current demand on that channel. Confirm that the combined motor running current and stall current are within the driver's and power supply's ratings.

_A detailed motor wiring diagram will be added in a future documentation update. Coming soon._

## 6. Software and Development Tools

| Tool / Technology  | Purpose                                                 |
| ------------------ | ------------------------------------------------------- |
| ESP32              | Microcontroller platform                                |
| PlatformIO         | Embedded development environment and project management |
| Visual Studio Code | Code editor                                             |
| Arduino Framework  | Firmware development framework                          |
| C++                | Programming language                                    |
| Bluetooth Classic  | Wireless communication                                  |
| BluetoothSerial    | ESP32 Bluetooth serial communication library            |

## 7. Project Structure

```text
4WD_Bluetooth_Robotic_Car/
│
├── .pio/
├── .vscode/
│
├── doc/
│   ├── images/
│   └── BLUETOOTH_CONFIGURATION.md
│
├── include/
├── lib/
├── src/
│   └── main.cpp
│
├── test/
│
├── .gitignore
├── platformio.ini
└── README.md
```

### Important Files and Directories

- `src/main.cpp` — Main ESP32 firmware and robotic car control logic.
- `platformio.ini` — PlatformIO project configuration.
- `doc/BLUETOOTH_CONFIGURATION.md` — Bluetooth setup, connection, commands, testing and troubleshooting guide.
- `doc/images/` — Project images and documentation illustrations.
- `include/` — Project header files.
- `lib/` — Project-specific libraries.
- `test/` — PlatformIO test directory.
- `.pio/` — PlatformIO build files and generated project data.
- `.vscode/` — Visual Studio Code workspace configuration.

## 8. Bluetooth Communication

The ESP32 uses the `BluetoothSerial` library to establish a Bluetooth Classic serial connection with a mobile device.

The configured Bluetooth device name is:

```text
4WD_Bluetooth_Robot
```

The mobile application used during development is **BLE Controller**, with its Bluetooth Classic mode selected.

Although the application name includes BLE, this project communicates using Bluetooth Classic. Do not select the application's BLE mode when connecting to this project.

## 9. Mobile Application Controls

The robotic car accepts single-character commands from the mobile application.

### 9.1 Movement Commands

| Command | Action        |
| ------- | ------------- |
| `F`     | Move forward  |
| `B`     | Move backward |
| `L`     | Turn left     |
| `R`     | Turn right    |
| `S`     | Stop          |

### 9.2 Speed Commands

| Command | Speed Level | Motor Speed |
| ------- | ----------: | ----------: |
| `1`     |           1 |         100 |
| `2`     |           2 |         130 |
| `3`     |           3 |         160 |
| `4`     |           4 |         180 |
| `5`     |           5 |         200 |
| `6`     |           6 |         220 |
| `7`     |           7 |         255 |

The initial motor speed is set to `90`.

The firmware also converts lowercase alphabetic commands to uppercase before processing them.

## 10. Motor Speed Control

The project provides seven selectable speed levels, ranging from 100 to 255.

Selecting a new speed level updates the stored motor speed. The selected speed is applied the next time a movement command is executed; it does not immediately change the speed of a vehicle that is already moving.

For example:

1. Send `3` to select speed level 3.
2. Send `F` to move forward using the selected speed.
3. Send `S` to stop the vehicle.

## 11. How It Works

1. The ESP32 initializes its motor-control pins and Bluetooth Classic service.
2. The mobile device connects to the ESP32 using the configured Bluetooth name.
3. The mobile application sends a movement or speed command.
4. The ESP32 reads and processes the incoming character.
5. The firmware controls the left and right motor groups through the L298N motor driver.
6. The vehicle performs the requested movement.
7. The firmware monitors the Bluetooth connection and command activity to apply its stopping behaviour.

## 12. Testing and Verification

Before using the robotic car normally, test the hardware, motor arrangement, Bluetooth connection and individual control functions.

Do not assume that the vehicle will move correctly immediately after uploading the firmware. Motor orientation, wiring, power supply conditions and mobile application settings can affect its behaviour.

### 12.1 Initial Hardware Inspection

Before powering the vehicle:

1. Confirm that the ESP32 is securely connected.
2. Check the connections between the ESP32 and L298N.
3. Confirm that the left-side motors are connected to the first L298N output channel.
4. Confirm that the right-side motors are connected to the second L298N output channel.
5. Check that motor wires are secure and cannot easily touch one another.
6. Inspect the battery and power connections.
7. Ensure the wheels can rotate freely.
8. Keep the vehicle raised or the wheels clear of the ground during initial motor testing.

Disconnect power before changing motor wiring.

### 12.2 Test the Left Motor Group

Test the two motors connected to the first L298N output channel.

- Activate the left motor group using the appropriate firmware movement operation.
- Observe the front-left and rear-left motors.
- Confirm that both motors rotate in the same physical direction.
- If one rotates in the opposite direction, disconnect power and reverse the two wires of that motor.
- Repeat the test until both motors behave consistently.

### 12.3 Test the Right Motor Group

Repeat the same procedure for the second L298N output channel.

- Observe the front-right and rear-right motors.
- Confirm that both rotate in the same physical direction.
- If one rotates in the opposite direction, disconnect power and reverse the two wires of that motor.
- Repeat the test until both motors behave consistently.

**Important:** The two motors on each side must work together as one motor group. A motor rotating in the opposite direction from the other motor on its side can cause the vehicle to move incorrectly or struggle to move.

### 12.4 Test the Complete Vehicle

After verifying both motor groups, place the vehicle on a suitable flat surface.

Test each movement command individually:

| Test     | Command | Expected Behaviour     |
| -------- | ------- | ---------------------- |
| Forward  | `F`     | Vehicle moves forward  |
| Backward | `B`     | Vehicle moves backward |
| Left     | `L`     | Vehicle turns left     |
| Right    | `R`     | Vehicle turns right    |
| Stop     | `S`     | All motors stop        |

Perform each test briefly and observe the vehicle's actual movement.

If the vehicle moves in the opposite direction to the command, stop it and inspect the motor arrangement and direction configuration before continuing.

Do not compensate for an incorrectly connected motor by randomly changing several wires or code settings at once. Identify the affected motor group and correct one issue at a time.

### 12.5 Test the Bluetooth Connection

1. Power on the robotic car.
2. Open the BLE Controller application.
3. Select Bluetooth Classic mode.
4. Connect to `4WD_Bluetooth_Robot`.
5. Confirm that the application reports a successful connection.
6. Send a movement command.
7. Observe whether the vehicle responds.
8. Send the stop command and confirm that the vehicle stops.

### 12.6 Test Each Mobile Controller Button

Test every configured controller button individually.

- Forward must send `F`.
- Backward must send `B`.
- Left must send `L`.
- Right must send `R`.
- Stop must send `S`.
- Speed buttons must send the corresponding digits from `1` to `7`.

If a button does not produce the expected movement, do not immediately assume the ESP32 or motor driver is faulty.

First verify the actual character being transmitted by the mobile application. The application must send the command characters expected by the firmware.

### 12.7 Test the Speed Levels

Test the seven speed levels one after another.

For each level:

1. Send the corresponding speed command.
2. Send a movement command.
3. Observe the motor response.
4. Stop the vehicle before selecting the next level if necessary.
5. Repeat the procedure for all seven levels.

Remember that selecting a speed level changes the stored speed value. The new value is applied when the next movement command is executed.

### 12.8 Test the Automatic Stop Behaviour

The firmware includes a command timeout of 700 milliseconds.

To test it:

1. Connect the mobile application.
2. Start moving the vehicle.
3. Stop sending new movement commands while keeping the Bluetooth connection active.
4. Observe whether the vehicle stops after the configured timeout.
5. Repeat the test to confirm consistent behaviour.

The mobile controller should also be configured to send movement commands continuously while a direction button is held, if that option is available. A single movement command may result in the vehicle stopping after the timeout.

### 12.9 Test Bluetooth Disconnection

1. Connect the mobile application to the ESP32.
2. Start moving the vehicle.
3. Disconnect the mobile application or disable its Bluetooth connection.
4. Confirm that the vehicle stops.
5. Reconnect and test the controls again.

This verifies that the firmware responds to loss of the Bluetooth client while the vehicle is moving.

## 13. Safety and Behaviour

The firmware includes two important stopping behaviours.

**Bluetooth disconnection:** If the mobile device disconnects while the vehicle is moving, the ESP32 stops the motors.

**Command timeout:** While connected and moving, if no new command is received within 700 milliseconds, the firmware automatically stops the vehicle.

These behaviours help prevent the vehicle from continuing to move without active control commands.

Always test the vehicle in a clear area, keep hands away from moving wheels and disconnect the power supply before changing motor wiring.

## 14. Getting Started

### Requirements

Before working with the project, install:

- Visual Studio Code.
- The PlatformIO IDE extension for Visual Studio Code.
- A compatible ESP32 development board.
- A USB data cable.
- The required hardware components.

### Step 1: Clone the Repository

```bash
git clone https://github.com/sakaxo/esp32-bluetooth-robotic-car.git
```

### Step 2: Open the Project

Open Visual Studio Code and select the cloned `4WD_Bluetooth_Robotic_Car` project folder.

PlatformIO should recognize the project through its `platformio.ini` configuration file.

### Step 3: Connect the ESP32

Connect the ESP32 DevKit V1 to your computer using a suitable USB data cable.

### Step 4: Build the Project

Use the PlatformIO **Build** command to compile the firmware and check for errors.

### Step 5: Upload the Firmware

Use the PlatformIO **Upload** command to upload the compiled firmware to the ESP32.

### Step 6: Open the Serial Monitor

Use the PlatformIO **Monitor** command to view startup messages and other serial output.

The firmware uses a serial baud rate of `115200`.

### Step 7: Connect Through Bluetooth

- Power the robotic car.
- Open the BLE Controller application.
- Select its Bluetooth Classic mode.
- Connect to `4WD_Bluetooth_Robot`.
- Test the movement and speed commands.

## 15. Troubleshooting

If the robotic car does not respond as expected, consult the detailed guide:

[`doc/BLUETOOTH_CONFIGURATION.md`](doc/BLUETOOTH_CONFIGURATION.md)

The guide covers connection issues, incorrect commands, motor direction, power supply problems, timeout behaviour and testing procedures.

## 16. Project Objectives

This project provides practical experience in:

- ESP32 programming.
- Embedded C++ development.
- Bluetooth Classic communication.
- DC motor control.
- Motor driver interfacing.
- Four-wheel robotic vehicle design.
- Wireless control systems.
- Hardware integration and troubleshooting.

## 17. Future Development

Potential areas for future development include:

- Wi-Fi-based robotic car control.
- Camera integration and live video streaming.
- Obstacle detection and avoidance.
- Environmental sensing.
- Remote visual feedback.
- Autonomous navigation.

These are future development possibilities and are not presented as features of the current implementation.

## 18. Project Attribution

Developed under **Xonovate Code Champions**, an initiative focused on equipping young people with practical skills in coding, robotics, electronics and emerging technologies.

**Hands-On. Minds-On. Future-Ready.**

## 19. Connect

**Xonovate Code Champions:**  
https://www.xonovatecodechampions.com/

**Developer:** Sebastian Akaxoxo

- **Portfolio:** https://sebastian.xonovate.com/
- **GitHub:** https://github.com/sakaxo
- **LinkedIn:** https://www.linkedin.com/in/sebastianakaxoxo/
- **Facebook:** https://web.facebook.com/sebastian.akaxoxo/

---

_Building practical solutions through software, electronics and robotics._
