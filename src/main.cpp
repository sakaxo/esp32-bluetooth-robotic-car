
#include <Arduino.h>
#include "BluetoothSerial.h"

// ========================================
// 4WD BLUETOOTH ROBOTIC CAR
// ESP32 DevKit V1 + L298N
// ========================================

BluetoothSerial SerialBT;

// L298N motor driver pins
constexpr int ENA = 25;
constexpr int IN1 = 26;
constexpr int IN2 = 27;

constexpr int ENB = 33;
constexpr int IN3 = 14;
constexpr int IN4 = 13;

// Bluetooth configuration
const char* DEVICE_NAME = "4WD_Bluetooth_Robot";

// Motor configuration
int motorSpeed = 90;

// Safety timeout
const unsigned long COMMAND_TIMEOUT = 700;

unsigned long lastCommandTime = 0;

bool isMoving = false;
bool timeoutReported = false;

// ========================================
// STOP MOTORS
// ========================================

void stopCar() {

    analogWrite(ENA, 0);
    analogWrite(ENB, 0);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    isMoving = false;
}

// ========================================
// MOTOR CONTROL
// ========================================

void setMotorSpeed(int leftSpeed, int rightSpeed) {

    leftSpeed = constrain(leftSpeed, -255, 255);
    rightSpeed = constrain(rightSpeed, -255, 255);

    // LEFT SIDE

    if (leftSpeed > 0) {
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
    }
    else if (leftSpeed < 0) {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
    }
    else {
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
    }

    // RIGHT SIDE

    if (rightSpeed > 0) {
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
    }
    else if (rightSpeed < 0) {
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
    }
    else {
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
    }

    analogWrite(ENA, abs(leftSpeed));
    analogWrite(ENB, abs(rightSpeed));

    isMoving = (leftSpeed != 0 || rightSpeed != 0);
}

// ========================================
// MOVEMENT FUNCTIONS
// ========================================

void moveForward() {
    setMotorSpeed(motorSpeed, motorSpeed);
    Serial.println("Forward");
}

void moveBackward() {
    setMotorSpeed(-motorSpeed, -motorSpeed);
    Serial.println("Backward");
}

void turnLeft() {
    setMotorSpeed(-motorSpeed, motorSpeed);
    Serial.println("Left");
}

void turnRight() {
    setMotorSpeed(motorSpeed, -motorSpeed);
    Serial.println("Right");
}

// ========================================
// COMMAND HANDLER
// ========================================

void processCommand(char command) {

    // Convert lowercase to uppercase
    if (command >= 'a' && command <= 'z') {
        command -= 32;
    }

    switch (command) {

        case 'F':
            moveForward();
            break;

        case 'B':
            moveBackward();
            break;

        case 'L':
            turnLeft();
            break;

        case 'R':
            turnRight();
            break;

        case 'S':
            stopCar();
            Serial.println("STOP");
            break;

        case '1':
            motorSpeed = 100;
            Serial.println("Speed: 100");
            break;

        case '2':
            motorSpeed = 130;
            Serial.println("Speed: 130");
            break;

        case '3':
            motorSpeed = 160;
            Serial.println("Speed: 160");
            break;

        case '4':
            motorSpeed = 180;
            Serial.println("Speed: 180");
            break;

        case '5':
            motorSpeed = 200;
            Serial.println("Speed: 200");
            break;

        case '6':
            motorSpeed = 220;
            Serial.println("Speed: 220");
            break;

        case '7':
            motorSpeed = 255;
            Serial.println("Speed: 255");
            break;

        default:
            Serial.print("Unknown command: ");
            Serial.println(command);
            break;
    }
}

// ========================================
// SETUP
// ========================================

void setup() {

    Serial.begin(115200);

    // Configure motor pins
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);

    pinMode(ENB, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    stopCar();

    // Start Bluetooth Classic
    if (!SerialBT.begin(DEVICE_NAME)) {
        Serial.println("Bluetooth initialization failed!");
        while (true) {
            stopCar();
            delay(1000);
        }
    }

    Serial.println("==============================");
    Serial.println("4WD Bluetooth Robotic Car");
    Serial.println("ESP32 initialized");
    Serial.print("Bluetooth name: ");
    Serial.println(DEVICE_NAME);
    Serial.println("==============================");
}

// ========================================
// MAIN LOOP
// ========================================

void loop() {

    // Check Bluetooth connection
    if (!SerialBT.hasClient()) {

        if (isMoving) {
            stopCar();
        }

        timeoutReported = false;
        delay(20);
        return;
    }

    // Read Bluetooth commands
    while (SerialBT.available()) {

        char command = SerialBT.read();

        // Ignore line endings
        if (command == '\n' || command == '\r') {
            continue;
        }

        lastCommandTime = millis();
        timeoutReported = false;

        Serial.print("Received: ");
        Serial.println(command);

        processCommand(command);
    }

    // Stop if commands stop arriving
    if (isMoving &&
        millis() - lastCommandTime > COMMAND_TIMEOUT) {

        stopCar();

        if (!timeoutReported) {
            Serial.println("Safety timeout: Robot stopped");
            timeoutReported = true;
        }
    }

    delay(10);
}
