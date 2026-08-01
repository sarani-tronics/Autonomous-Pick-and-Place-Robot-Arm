# Autonomous Pick and Place Robot Arm
An Arduino based autonomous robotic arm capable of detecting, identifying, and sorting colored objects without manual intervention. The system combines multiple sensors with coordinated motor control to perform an automated pick and place operation.

The robot detects the presence of an object using an IR sensor and confirms its proximity with an HC-SR04 ultrasonic sensor. It identifies the object's color (Red, Green, or Blue) using a TCS3200 color sensor and displays the detected color through an RGB LED. A PCA9685 servo driver controls the robotic arm and gripper for smooth movement, while a 28BYJ-48 stepper motor rotates the base to place objects into predefined locations based on their detected color. After each sorting cycle, the robot automatically returns to its home position.

The project is built using an Arduino Uno, TCS3200 Color Sensor, IR Obstacle Sensor, HC-SR04 Ultrasonic Sensor, PCA9685 16-Channel Servo Driver, Servo Motors (Arm and Gripper), 28BYJ-48 Stepper Motor with ULN2003 Driver, RGB LED, and an External Power Supply.
