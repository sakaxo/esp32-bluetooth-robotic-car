# Bluetooth Configuration, Testing and Troubleshooting Guide

This guide explains how to configure, connect, test and troubleshoot the 4WD Bluetooth-Controlled Robotic Car.

The project uses an ESP32 DevKit V1, an L298N motor driver and Bluetooth Classic communication to control a four-wheel robotic vehicle through a compatible mobile application.

The guide is intended to help users verify that the complete system works correctly, from the Bluetooth connection and mobile controller to the physical movement of the motors.

## 1. Project Demonstration

Watch the robotic car demonstration to see the project in operation.

[![4WD Bluetooth-Controlled Robotic Car Demonstration](https://img.youtube.com/vi/H0EFn_60p7Q/0.jpg)](https://www.youtube.com/shorts/H0EFn_60p7Q)

**[Watch the 4WD Bluetooth-Controlled Robotic Car on YouTube](https://www.youtube.com/shorts/H0EFn_60p7Q)**

## 2. Project Configuration

| Setting                     | Configuration         |
| --------------------------- | --------------------- |
| Microcontroller             | ESP32 DevKit V1       |
| Development environment     | PlatformIO            |
| Code editor                 | Visual Studio Code    |
| Programming language        | C++                   |
| Framework                   | Arduino Framework     |
| Wireless communication      | Bluetooth Classic     |
| Bluetooth library           | BluetoothSerial       |
| Bluetooth device name       | `4WD_Bluetooth_Robot` |
| Motor driver                | L298N                 |
| Mobile application          | BLE Controller        |
| Application connection mode | Bluetooth Classic     |
| Serial Monitor baud rate    | 115200                |
| Initial motor speed         | 90                    |
| Command timeout             | 700 milliseconds      |

**Important:** Although the mobile application is called BLE Controller, this project uses its Bluetooth Classic mode. It does not use Bluetooth Low Energy (BLE).

## 3. Hardware and Software Requirements

### 3.1 Hardware

- ESP32 DevKit V1.
- L298N motor driver.
- Four DC geared motors.
- 4WD robotic car chassis.
- Compatible battery or power supply.
- Jumper wires.
- Bluetooth-enabled mobile phone.
- USB data cable for programming the ESP32.

### 3.2 Software

- Visual Studio Code.
- PlatformIO IDE extension.
- ESP32-compatible PlatformIO project configuration.
- BLE Controller mobile application with Bluetooth Classic support.

## 4. ESP32 and Motor Driver Connections

The ESP32 communicates with the L298N motor driver through six GPIO connections.

### 4.1 Pin Configuration

| L298N Pin | ESP32 GPIO | Description                     |
| --------- | ---------: | ------------------------------- |
| ENA       |         25 | Left motor group speed control  |
| IN1       |         26 | Left motor group direction      |
| IN2       |         27 | Left motor group direction      |
| ENB       |         33 | Right motor group speed control |
| IN3       |         14 | Right motor group direction     |
| IN4       |         13 | Right motor group direction     |

The ENA and ENB pins control motor speed, while the direction pins determine the direction of rotation of each motor group.

### 4.2 Motor Grouping

The vehicle uses two motor groups.

**First L298N output channel — Left side**

- Front-left motor.
- Rear-left motor.

**Second L298N output channel — Right side**

- Front-right motor.
- Rear-right motor.

Both motors on each side are connected in parallel to their respective motor driver output channel.

### 4.3 Important Motor Direction Requirement

The two motors on the same side must rotate in the same physical direction when tested.

For example:

- The front-left and rear-left motors must rotate consistently with each other.
- The front-right and rear-right motors must also rotate consistently with each other.

If one motor on a side rotates opposite to the other:

1. Disconnect the power supply.
2. Identify the motor rotating in the opposite direction.
3. Reverse the two motor wires of that particular motor.
4. Reconnect the power supply.
5. Test the motor group again.

Do not proceed to full vehicle testing until both motor groups have been checked.

**Electrical consideration:** Two motors connected in parallel to one L298N output channel draw a combined current. Confirm that the total running current and stall current are within the motor driver's and power supply's ratings. Do not assume that a motor driver can safely support two motors simply because it has two output terminals.

_A detailed motor wiring diagram will be added in a future documentation update. Coming soon._

## 5. Bluetooth Configuration

### 5.1 Bluetooth Device Name

The ESP32 identifies itself using the following Bluetooth device name:

```text
4WD_Bluetooth_Robot
```

The name is defined in the firmware through the `DEVICE_NAME` configuration.

```cpp
#define DEVICE_NAME "4WD_Bluetooth_Robot"
```

To use a different device name, update the configuration in `src/main.cpp` and upload the firmware again.

The mobile application will then identify the robotic car using the new name.

### 5.2 Establishing a Bluetooth Connection

Follow these steps:

1. Power on the robotic car.
2. Wait for the ESP32 to initialize.
3. Open the BLE Controller application.
4. Select Bluetooth Classic mode.
5. Search for available Bluetooth devices.
6. Find `4WD_Bluetooth_Robot`.
7. Select the device and establish the connection.
8. Once connected, open the controller interface and prepare to send commands.

Make sure you are using Bluetooth Classic mode, not the BLE connection mode.

### 5.3 Understanding the Communication Method

The ESP32 uses the `BluetoothSerial` library to receive commands from the mobile application.

The application sends individual characters, and the firmware processes them as control instructions.

For example:

- `F` requests forward movement.
- `B` requests backward movement.
- `L` requests a left turn.
- `R` requests a right turn.
- `S` requests a stop.

The firmware also accepts lowercase alphabetic movement commands by converting them to uppercase before processing them.

## 6. Mobile Application Command Configuration

The mobile controller must send the exact characters expected by the ESP32 firmware.

### 6.1 Movement Commands

| Command | Function | Expected Behaviour         |
| ------- | -------- | -------------------------- |
| `F`     | Forward  | Moves the vehicle forward  |
| `B`     | Backward | Moves the vehicle backward |
| `L`     | Left     | Turns the vehicle left     |
| `R`     | Right    | Turns the vehicle right    |
| `S`     | Stop     | Stops the vehicle          |

### 6.2 Speed Commands

| Command | Speed Level | Motor Speed |
| ------- | ----------: | ----------: |
| `1`     |           1 |         100 |
| `2`     |           2 |         130 |
| `3`     |           3 |         160 |
| `4`     |           4 |         180 |
| `5`     |           5 |         200 |
| `6`     |           6 |         220 |
| `7`     |           7 |         255 |

The initial motor speed is `90`.

### 6.3 Configuring the Controller Buttons

If the mobile application allows custom button configuration, assign the following characters:

| Button   | Character |
| -------- | --------- |
| Forward  | `F`       |
| Backward | `B`       |
| Left     | `L`       |
| Right    | `R`       |
| Stop     | `S`       |
| Speed 1  | `1`       |
| Speed 2  | `2`       |
| Speed 3  | `3`       |
| Speed 4  | `4`       |
| Speed 5  | `5`       |
| Speed 6  | `6`       |
| Speed 7  | `7`       |

Ensure that each button sends the actual character, not a descriptive label such as "Forward" or "Speed Up".

### 6.4 Continuous Command Transmission

**Important: Understand the 700 ms command timeout.**

The firmware monitors incoming commands while the vehicle is moving. If no new command is received within 700 milliseconds, the ESP32 automatically stops the motors.

This means that a movement command sent only once may not keep the vehicle moving continuously.

For sustained movement, configure the mobile controller to repeatedly transmit the selected direction command while the corresponding movement button is held down, if the application supports this behaviour.

For example:

- While Forward is held, the application should continue sending `F`.
- While Backward is held, the application should continue sending `B`.
- When the movement button is released, the vehicle will stop if no further command arrives within the timeout period.

The actual stopping behaviour should still be verified during testing.

## 7. Testing and Verification Procedure

This is an important part of setting up the robotic car.

The hardware and controller should be tested systematically before normal operation. If a control function does not work as expected, test each part of the system instead of immediately changing the firmware.

### 7.1 Stage One: Initial Hardware Inspection

Before connecting the battery or powering the motors:

1. Inspect the ESP32 and L298N connections.
2. Confirm that the motor driver input pins match the GPIO assignments in the firmware.
3. Verify the left and right motor group connections.
4. Check that all motor wires are securely connected.
5. Inspect the power supply and battery connections.
6. Confirm that there are no exposed wires touching one another.
7. Ensure the wheels can rotate freely.

Keep the wheels raised or clear of the ground during initial motor tests.

Always disconnect power before adjusting the motor wiring.

### 7.2 Stage Two: Verify the ESP32

Before testing Bluetooth or motor movement:

1. Connect the ESP32 to your computer using a USB data cable.
2. Open the project in Visual Studio Code.
3. Confirm that PlatformIO recognizes the project.
4. Build the firmware.
5. Upload the firmware to the ESP32.
6. Open the PlatformIO Serial Monitor.
7. Set the monitor baud rate to `115200`.
8. Observe the startup messages.

The firmware should initialize the motor pins and attempt to start the Bluetooth Classic service.

If the project does not build or upload, resolve the development environment or connection issue before proceeding.

### 7.3 Stage Three: Verify the Motor Connections

Test each motor group before testing the complete vehicle.

**Test the left motor group**

1. Ensure the vehicle is securely positioned with its wheels clear of the ground.
2. Activate the first motor group using the appropriate movement operation.
3. Observe the front-left and rear-left motors.
4. Confirm that both rotate in the same physical direction.
5. If one rotates in the opposite direction, disconnect power and reverse its two wires.
6. Repeat the test.

**Test the right motor group**

1. Activate the second motor group.
2. Observe the front-right and rear-right motors.
3. Confirm that both rotate in the same physical direction.
4. If one rotates in the opposite direction, disconnect power and reverse its two wires.
5. Repeat the test.

Do not proceed until both motor groups have consistent physical rotation.

### 7.4 Stage Four: Verify the Bluetooth Connection

1. Power the robotic car.
2. Open the BLE Controller application.
3. Select Bluetooth Classic mode.
4. Search for `4WD_Bluetooth_Robot`.
5. Connect to the ESP32.
6. Check the application for a successful connection.
7. Open the Serial Monitor and observe the system output.

If the device is not visible, check the ESP32 power, firmware initialization and selected Bluetooth mode.

### 7.5 Stage Five: Test Individual Movement Commands

Test the movement commands one at a time.

| Test     | Command | Expected Result                              |
| -------- | ------- | -------------------------------------------- |
| Forward  | `F`     | Both motor groups drive the vehicle forward  |
| Backward | `B`     | Both motor groups drive the vehicle backward |
| Left     | `L`     | The vehicle turns left                       |
| Right    | `R`     | The vehicle turns right                      |
| Stop     | `S`     | All motors stop                              |

For each test:

1. Place the vehicle on a clear, flat surface.
2. Send the command briefly.
3. Observe the actual movement.
4. Compare the movement with the expected result.
5. Stop the vehicle before proceeding to the next command.

If a command produces unexpected movement, inspect the motor group wiring and direction configuration.

### 7.6 Stage Six: Test the Speed Levels

Test all seven speed commands.

For each speed level:

1. Send the corresponding digit.
2. Send a movement command.
3. Observe the motor response.
4. Stop the vehicle.
5. Select the next speed level.
6. Repeat until all seven levels have been tested.

The selected speed is stored by the firmware and applied during the next movement command. Selecting a new speed does not immediately change the speed of a vehicle that is already moving.

### 7.7 Stage Seven: Test the Stop Command

1. Start the vehicle using a movement command.
2. Send `S`.
3. Confirm that both motor groups stop.
4. Repeat with different movement directions.

The stop command should bring the vehicle to a stop by disabling motor PWM and setting the direction pins LOW.

### 7.8 Stage Eight: Test the Command Timeout

The configured command timeout is 700 milliseconds.

To verify it:

1. Connect the mobile application.
2. Start the vehicle moving.
3. Keep the Bluetooth connection active.
4. Stop transmitting movement commands.
5. Observe whether the vehicle stops after the timeout.
6. Repeat the test.

If the vehicle stops after a short period, this may be the expected timeout behaviour rather than a motor fault.

### 7.9 Stage Nine: Test Bluetooth Disconnection

1. Connect the mobile application to the ESP32.
2. Start the vehicle moving.
3. Disconnect the mobile application or disable the Bluetooth connection.
4. Confirm that the motors stop.
5. Reconnect the application.
6. Send a new movement command to verify that control works again.

This confirms that the firmware handles loss of the Bluetooth client while the vehicle is moving.

## 8. Using the Serial Monitor for Troubleshooting

The Serial Monitor is useful when the vehicle does not respond to the mobile controller.

The firmware uses a serial baud rate of `115200` and prints received Bluetooth characters and system messages.

To inspect the incoming commands:

1. Connect the ESP32 to your computer.
2. Open the project in Visual Studio Code.
3. Open the PlatformIO Serial Monitor.
4. Set the baud rate to `115200`.
5. Connect the mobile application to the ESP32.
6. Press the movement and speed buttons individually.
7. Observe the Serial Monitor output.

Check whether the expected characters are received.

For example, pressing the Forward button should result in the firmware receiving `F`.

If the application sends a different character, the corresponding movement will not be executed as intended.

Use this process to identify whether the issue is with the mobile controller configuration or the ESP32 command-processing logic.

## 9. Troubleshooting Guide

If the robotic car does not work as expected, use the following checks.

### 9.1 ESP32 Does Not Connect to the Computer

Possible causes:

- USB cable does not support data transfer.
- Incorrect serial port selected.
- Missing or incompatible USB driver.
- ESP32 is not powered properly.

Recommended checks:

1. Try another USB data cable.
2. Confirm that the ESP32 is detected by the computer.
3. Check the selected port in PlatformIO.
4. Try another USB port.
5. Confirm that the board is receiving power.

### 9.2 Firmware Does Not Build or Upload

Possible causes:

- Incorrect PlatformIO configuration.
- Incorrect board selection.
- Missing or incompatible development platform.
- Upload port problem.
- ESP32 not entering upload mode.

Recommended checks:

1. Inspect `platformio.ini`.
2. Confirm that the selected board matches the ESP32 DevKit V1.
3. Check the PlatformIO build output.
4. Confirm the correct serial port.
5. Try the BOOT button during upload if the board does not enter upload mode automatically.

### 9.3 Bluetooth Device Does Not Appear

Possible causes:

- ESP32 is not powered.
- Bluetooth Classic initialization failed.
- The mobile application is using BLE mode.
- The device name has been changed in the firmware.
- Bluetooth permissions or discovery settings are preventing detection.

Recommended checks:

1. Confirm that the ESP32 is powered.
2. Open the Serial Monitor and inspect the startup output.
3. Confirm that Bluetooth Classic mode is selected.
4. Search for `4WD_Bluetooth_Robot`.
5. Check the configured device name in `src/main.cpp`.

### 9.4 Bluetooth Connects but the Vehicle Does Not Move

Possible causes:

- Controller sends incorrect command characters.
- Motor driver is not powered correctly.
- Incorrect ESP32-to-L298N wiring.
- Motor power supply is insufficient.
- Motor connections are loose.

Recommended checks:

1. Open the Serial Monitor.
2. Press the Forward button.
3. Check whether `F` is received.
4. Repeat for the other movement commands.
5. Verify the motor driver connections.
6. Check the motor power supply.
7. Test the motor groups separately.

If the expected characters are not received, investigate the mobile application configuration before changing the motor wiring.

### 9.5 A Controller Button Does Not Work

Possible causes:

- The button is configured with the wrong character.
- The application sends a different command format.
- The application is not transmitting while the button is held.
- The firmware receives data that does not match the expected command.

Recommended checks:

1. Open the Serial Monitor.
2. Press the affected button.
3. Observe the received character.
4. Compare it with the command table in this guide.
5. Correct the button configuration if necessary.
6. Test the button again.

If using another controller application, confirm that it supports Bluetooth Classic serial communication and can send the required single-character commands.

### 9.6 The Vehicle Moves in the Wrong Direction

Possible causes:

- One motor is connected with reversed polarity.
- The left and right motor groups are incorrectly arranged.
- Motor orientation is inconsistent.
- The direction configuration does not match the physical motor arrangement.

Recommended checks:

1. Stop the vehicle.
2. Disconnect the power supply.
3. Inspect the left motor group.
4. Confirm that both left-side motors rotate in the same physical direction.
5. Inspect the right motor group.
6. Confirm that both right-side motors rotate in the same physical direction.
7. Reverse the two wires of any motor rotating opposite to its partner.
8. Test the complete vehicle again.

Make adjustments one motor at a time so the source of the problem remains clear.

### 9.7 One Motor Does Not Rotate

Possible causes:

- Loose motor wire.
- Faulty motor.
- Incorrect motor output connection.
- Mechanical obstruction.
- Insufficient power.

Recommended checks:

1. Disconnect power.
2. Inspect the affected motor's wiring.
3. Check whether the wheel or gearbox is obstructed.
4. Verify the corresponding L298N output connection.
5. Test the motor separately using an appropriate safe motor-testing arrangement.

### 9.8 The Vehicle Stops Unexpectedly

Possible causes:

- Bluetooth connection is unstable.
- The mobile application sends commands only once.
- No new command arrives within 700 milliseconds.
- The power supply cannot maintain the required current.

Recommended checks:

1. Check the Bluetooth connection.
2. Observe the Serial Monitor.
3. Confirm that the application repeatedly sends movement commands while a direction button is held.
4. Verify the battery and motor power connections.
5. Check the motor driver's current capability.

Remember that the 700 ms timeout is an intentional safety feature.

### 9.9 The Vehicle Moves Slowly or Behaves Inconsistently

Possible causes:

- Low battery voltage.
- Insufficient current supply.
- Excessive mechanical friction.
- Incorrect motor wiring.
- Motor driver overheating.
- High combined current demand from two motors on one channel.

Recommended checks:

1. Check the battery voltage under load.
2. Inspect all motor connections.
3. Check that the wheels rotate freely.
4. Confirm that the motor driver is suitable for the combined motor current.
5. Verify that the power supply is appropriate for the motors and driver.

## 10. Using Another Bluetooth Controller

The project is not limited to one mobile application.

Another application can be used if it supports Bluetooth Classic serial communication and can send the expected characters.

The controller must send the following values:

```text
F = Forward
B = Backward
L = Left
R = Right
S = Stop

1 = Speed Level 1
2 = Speed Level 2
3 = Speed Level 3
4 = Speed Level 4
5 = Speed Level 5
6 = Speed Level 6
7 = Speed Level 7
```

If the alternative application uses different characters or a different communication format, the firmware's command-processing logic must be adapted accordingly.

## 11. PlatformIO Development and Firmware Upload

The project uses PlatformIO in Visual Studio Code.

### 11.1 Project Structure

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

### 11.2 Build and Upload Instructions

1. Open Visual Studio Code.
2. Open the `4WD_Bluetooth_Robotic_Car` project folder.
3. Confirm that PlatformIO recognizes the project.
4. Connect the ESP32 to the computer.
5. Select the appropriate serial port.
6. Run the PlatformIO Build command.
7. Resolve any compilation errors.
8. Run the PlatformIO Upload command.
9. Open the PlatformIO Serial Monitor.
10. Set the baud rate to `115200`.
11. Observe the firmware startup messages.

The main firmware is located in `src/main.cpp`, while the project configuration is maintained in `platformio.ini`.

## 12. Safety Recommendations

- Disconnect power before changing motor wiring.
- Keep hands away from moving wheels and gears.
- Test the vehicle in an open area.
- Raise the wheels during initial motor tests.
- Avoid short-circuiting the motor driver terminals.
- Check the power supply's voltage and current ratings.
- Confirm that the L298N can handle the combined current of the two motors on each channel.
- Stop the vehicle before inspecting mechanical problems.
- Do not leave the vehicle running unattended during testing.

## 13. Final Verification Checklist

Before considering the robotic car ready for normal operation, confirm the following:

- [ ] ESP32 firmware builds successfully.
- [ ] Firmware uploads successfully.
- [ ] Serial Monitor displays startup messages.
- [ ] Bluetooth Classic initializes successfully.
- [ ] Mobile application connects to the ESP32.
- [ ] The expected Bluetooth device name is displayed.
- [ ] Forward command works.
- [ ] Backward command works.
- [ ] Left command works.
- [ ] Right command works.
- [ ] Stop command works.
- [ ] All seven speed levels have been tested.
- [ ] Both left-side motors rotate consistently.
- [ ] Both right-side motors rotate consistently.
- [ ] Complete vehicle movement matches the commands.
- [ ] Command timeout stopping behaviour works.
- [ ] Bluetooth disconnection stopping behaviour works.
- [ ] Motor and power supply connections have been inspected.

## 14. Summary

The 4WD Bluetooth-Controlled Robotic Car combines ESP32 programming, Bluetooth Classic communication and DC motor control to create a remotely controlled four-wheel robotic vehicle.

Successful operation depends on more than uploading the firmware. The motor groups must be connected correctly, the mobile controller must transmit the expected commands, and the complete vehicle must be tested to confirm that its physical movement matches the requested actions.

When something does not work, test each part of the system systematically using the procedures in this guide.

## Project Links

**GitHub Repository:**  
https://github.com/sakaxo/esp32-bluetooth-robotic-car

**Project Demonstration:**  
https://www.youtube.com/shorts/H0EFn_60p7Q

**Xonovate Code Champions:**  
https://www.xonovatecodechampions.com/

**Developer:** Sebastian Akaxoxo  
https://sebastian.xonovate.com/

---

_Building practical solutions through software, electronics and robotics._
