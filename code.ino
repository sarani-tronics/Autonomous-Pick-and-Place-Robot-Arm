#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <Stepper.h>

// ---------------- Pin Definitions ----------------

// TCS3200 Color Sensor
#define S0 8
#define S1 9
#define S2 10
#define S3 11
#define OUT_PIN 12

// RGB LED
#define RED_LED    5
#define GREEN_LED  6
#define BLUE_LED   7

// Object Detection
#define IR_SENSOR  2

// Ultrasonic Sensor
#define TRIG_PIN   3
#define ECHO_PIN   4

// Stepper Motor (28BYJ-48 + ULN2003)
#define IN1 A0
#define IN2 A1
#define IN3 A2
#define IN4 A3

// Stepper Configuration
#define STEPS_PER_REV 2048
#define STEPS_PER_DEG 5.68
Stepper stepper(STEPS_PER_REV, IN1, IN3, IN2, IN4);

// Servo Controller (PCA9685)
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SERVO_LEFT   0
#define SERVO_RIGHT  1
#define SERVO_GRIP   2
#define SERVO_SPEED  80

// Detected object colors
enum Color { NONE, RED, GREEN, BLUE };
Color currentColor = NONE;

void setup() {
  Serial.begin(9600);

  // Initialize color sensor
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT_PIN, INPUT);

  // Initialize RGB LED
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  // Initialize object detection sensors
  pinMode(IR_SENSOR, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Set TCS3200 frequency scaling (20%)
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  // Initialize servo driver and stepper
  pwm.begin();
  pwm.setPWMFreq(60);
  stepper.setSpeed(10);

  setLED(false, false, false);
}

void loop() {

  // Check if an object is detected
  if (digitalRead(IR_SENSOR) == LOW) {

    float distance = getUltrasonicDistance();
    Serial.print("Distance: ");
    Serial.println(distance);

    // Process only nearby objects
    if (distance < 20.0) {

      currentColor = detectColor();

      // Display detected color
      showColorLED(currentColor);

      // Pick and sort recognized objects
      if (currentColor != NONE) {
        pickAndPlace(currentColor);
      }
    }

  } else {
    setLED(false, false, false);
  }

  delay(300);
}

// Measure object distance using ultrasonic sensor
float getUltrasonicDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);

  return duration * 0.034 / 2.0;
}

// Read one color channel from the TCS3200 sensor
int readColor(bool s2, bool s3) {

  digitalWrite(S2, s2);
  digitalWrite(S3, s3);

  delay(50);

  int duration = pulseIn(OUT_PIN, LOW);

  return (duration == 0) ? 1 : duration;
}

// Detect dominant object color
Color detectColor() {

  int red   = readColor(LOW, LOW);
  int green = readColor(HIGH, HIGH);
  int blue  = readColor(LOW, HIGH);

  float total = red + green + blue;

  float rRatio = red / total;
  float gRatio = green / total;
  float bRatio = blue / total;

  Serial.print("R = ");
  Serial.print(red);

  Serial.print(" | G = ");
  Serial.print(green);

  Serial.print(" | B = ");
  Serial.println(blue);

  if (rRatio > 0.45 && rRatio > gRatio && rRatio > bRatio)
    return RED;

  if (gRatio > 0.45 && gRatio > rRatio && gRatio > bRatio)
    return GREEN;

  if (bRatio > 0.45 && bRatio > rRatio && bRatio > gRatio)
    return BLUE;

  return NONE;
}

// Illuminate RGB LED according to detected color
void showColorLED(Color c) {

  digitalWrite(RED_LED, c == RED ? HIGH : LOW);
  digitalWrite(GREEN_LED, c == GREEN ? HIGH : LOW);
  digitalWrite(BLUE_LED, c == BLUE ? HIGH : LOW);
}

// Control RGB LED state
void setLED(bool redOn, bool greenOn, bool blueOn) {

  digitalWrite(RED_LED, redOn ? HIGH : LOW);
  digitalWrite(GREEN_LED, greenOn ? HIGH : LOW);
  digitalWrite(BLUE_LED, blueOn ? HIGH : LOW);
}

// Move a servo smoothly to the target position
void vSlow_Move_Servo(uint8_t channel, int fromDeg, int toDeg, int speed) {

  int step = (fromDeg < toDeg) ? 1 : -1;

  for (int pos = fromDeg; pos != toDeg; pos += step) {

    pwm.setPWM(channel, 0, map(pos, 0, 180, 102, 512));
    delay(speed);

  }

  pwm.setPWM(channel, 0, map(toDeg, 0, 180, 102, 512));
}

// Pick the object and place it in the corresponding bin
void pickAndPlace(Color c) {

  // Grab object
  vSlow_Move_Servo(SERVO_GRIP, 0, 30, SERVO_SPEED);

  // Lift arm
  vSlow_Move_Servo(SERVO_LEFT, 90, 120, SERVO_SPEED);

  // Retract arm
  vSlow_Move_Servo(SERVO_RIGHT, 120, 100, SERVO_SPEED);

  // Select drop location
  int angle = 0;

  if (c == RED)
    angle = 90;
  else if (c == GREEN)
    angle = 180;
  else if (c == BLUE)
    angle = -90;

  // Rotate platform
  int steps = angle * STEPS_PER_DEG;
  stepper.step(steps);

  // Move object to bin
  vSlow_Move_Servo(SERVO_RIGHT, 100, 120, SERVO_SPEED);

  // Release object
  vSlow_Move_Servo(SERVO_GRIP, 30, 0, SERVO_SPEED);

  // Return arm
  vSlow_Move_Servo(SERVO_LEFT, 120, 90, SERVO_SPEED);
  vSlow_Move_Servo(SERVO_RIGHT, 120, 100, SERVO_SPEED);

  // Return rotating base
  stepper.step(-steps);

  setLED(false, false, false);
}
