# Autonomous Pick and Place Robot Arm
An Arduino based autonomous robotic arm capable of detecting, identifying, and sorting colored objects without manual intervention. The system combines multiple sensors with coordinated motor control to perform an automated pick-and-place operation.

Features
        Detects the presence of an object using an IR sensor.
        Confirms object proximity with an ultrasonic sensor.
        Identifies object color (Red, Green, or Blue) using a TCS3200 color sensor.
        Displays the detected color using an RGB LED.
        Controls a multi-servo robotic arm through a PCA9685 servo driver for smooth arm and gripper movement.
        Rotates the base using a stepper motor to place objects into predefined locations based on their detected color.
        Automatically returns to the home position after each sorting cycle.
Hardware Used
        Arduino Uno
        TCS3200 Color Sensor
        IR Obstacle Sensor
        HC-SR04 Ultrasonic Sensor
        PCA9685 16-Channel Servo Driver
        Servo Motors (Arm and Gripper)
        28BYJ-48 Stepper Motor with ULN2003 Driver
        RGB LED
        External Power Supply
