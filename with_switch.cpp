/*
  Obstacle Avoiding + Bluetooth Control + Voice Control Robot Car
  Author: [Reyan ur Rehman]
  Mode Priority: Bluetooth/Voice > Obstacle Avoiding
*/

#include <Servo.h>
#include <AFMotor.h>

// Pin definitions
#define Echo A0
#define Trig A1
#define motor 10
#define Speed 170
#define spoint 103  // Servo center point

// Global variables
char value;
int distance;
int Left, Right, L, R;
int L1 = 0;
int R1 = 0;

Servo servo;
AF_DCMotor M1(1);
AF_DCMotor M2(2);
AF_DCMotor M3(3);
AF_DCMotor M4(4);

void setup() {
  Serial.begin(9600);
  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);
  servo.attach(motor);
  servo.write(spoint);  // Center the servo initially

  // Set motor speeds
  M1.setSpeed(Speed);
  M2.setSpeed(Speed);
  M3.setSpeed(Speed);
  M4.setSpeed(Speed);
}

void loop() {
  if (Serial.available() > 0) {
    value = Serial.read();
    Serial.println(value);

    // ================= Bluetooth Control =================
    if (value == 'F') {
      forward();
    } else if (value == 'B') {
      backward();
    } else if (value == 'L') {
      left();
    } else if (value == 'R') {
      right();
    } else if (value == 'S') {
      Stop();
    }

    // ================= Voice Control =====================
    else if (value == '^') {
      forward();
    } else if (value == '-') {
      backward();
    } else if (value == '<') {
      L = leftsee();
      servo.write(spoint);
      if (L >= 10 ) {
        left();
        delay(500);
        Stop();
      } else {
        Stop();
      }
    } else if (value == '>') {
      R = rightsee();
      servo.write(spoint);
      if (R >= 10 ) {
        right();
        delay(500);
        Stop();
      } else {
        Stop();
      }
    } else if (value == '*') {
      Stop();
    }
  }

  // ========== If no Bluetooth/Voice command: Enable Obstacle Avoiding ==========
  else {
    Obstacle();
  }
}

// ====================== Obstacle Avoiding Function ======================
void Obstacle() {
  distance = ultrasonic();

  if (distance <= 12) {
    Stop();
    backward();
    delay(300);
    Stop();

    L = leftsee();
    servo.write(spoint);
    delay(500);

    R = rightsee();
    servo.write(spoint);
    delay(500);

    if (L > R) {
      left();
      delay(500);
      Stop();
    } else {
      right();
      delay(500);
      Stop();
    }
  } else {
    forward();
  }
}

// ================= Ultrasonic Sensor Reading Function ==================
int ultrasonic() {
  digitalWrite(Trig, LOW);
  delayMicroseconds(4);
  digitalWrite(Trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trig, LOW);
  long t = pulseIn(Echo, HIGH);
  long cm = t / 29 / 2;
  return cm;
}

// ==================== Servo-Based Sensing ========================
int leftsee() {
  servo.write(180);
  delay(500);
  Left = ultrasonic();
  return Left;
}

int rightsee() {
  servo.write(20);
  delay(500);
  Right = ultrasonic();
  return Right;
}

// ===================== Motor Movement Functions ======================
void forward() {
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void backward() {
  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);
}

void right() {
  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void left() {
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);
}

void Stop() {
  M1.run(RELEASE);
  M2.run(RELEASE);
  M3.run(RELEASE);
  M4.run(RELEASE);
}
