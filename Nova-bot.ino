#include <Servo.h>
#include <AFMotor.h>

/* ====== FUNCTION DECLARATIONS (REQUIRED FOR ARDUINODROID) ====== */
void Obstacle();
void Bluetoothcontrol();
void voicecontrol();
int ultrasonic();
void forward();
void backward();
void left();
void right();
void Stop();

/* ================= PINS ================= */
#define Echo A0
#define Trig A1
#define SERVO_PIN 10

/* ================= SETTINGS ================= */
#define SPEED 170
#define CENTER 100
#define OBSTACLE_DISTANCE 15

/* ================= GLOBAL ================= */
char value;
int distance;

Servo servo;
AF_DCMotor M1(1);
AF_DCMotor M2(2);
AF_DCMotor M3(3);
AF_DCMotor M4(4);

/* ================= SETUP ================= */
void setup() {

  Serial.begin(9600);

  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);

  servo.attach(SERVO_PIN);
  servo.write(CENTER);

  M1.setSpeed(SPEED);
  M2.setSpeed(SPEED);
  M3.setSpeed(SPEED);
  M4.setSpeed(SPEED);
}

/* ================= LOOP ================= */
/*
  Uncomment ONLY ONE mode at a time
*/

void loop() {

  Obstacle();           // Obstacle Avoiding Mode

  //Bluetoothcontrol(); // Bluetooth Mode

  //voicecontrol();     // Voice Mode
}

/* ================= OBSTACLE MODE ================= */
void Obstacle() {

  distance = ultrasonic();

  if (distance <= OBSTACLE_DISTANCE && distance > 0) {

    Stop();

    backward();
    delay(400);
    Stop();
    delay(200);

    // Scan Left
    servo.write(170);
    delay(350);
    int leftDistance = ultrasonic();

    // Scan Right
    servo.write(20);
    delay(350);
    int rightDistance = ultrasonic();

    servo.write(CENTER);
    delay(350);

    if (leftDistance > rightDistance) {
      left();
      delay(800);   // Bigger turn
    } else {
      right();
      delay(800);
    }

    Stop();
    delay(200);
  }
  else {
    forward();
  }
}

/* ================= BLUETOOTH MODE ================= */
void Bluetoothcontrol() {

  if (Serial.available() > 0) {

    value = Serial.read();

    if (value == 'F') forward();
    else if (value == 'B') backward();
    else if (value == 'L') left();
    else if (value == 'R') right();
    else if (value == 'S') Stop();
  }
}

/* ================= VOICE MODE ================= */
void voicecontrol() {

  if (Serial.available() > 0) {

    value = Serial.read();

    if (value == '^') forward();
    else if (value == '-') backward();
    else if (value == '<') left();
    else if (value == '>') right();
    else if (value == '*') Stop();
  }
}

/* ================= ULTRASONIC ================= */
int ultrasonic() {

  digitalWrite(Trig, LOW);
  delayMicroseconds(2);

  digitalWrite(Trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(Trig, LOW);

  long duration = pulseIn(Echo, HIGH);
  int cm = duration / 29 / 2;

  return cm;
}

/* ================= MOVEMENT ================= */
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

void left() {
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);
}

void right() {
  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void Stop() {
  M1.run(RELEASE);
  M2.run(RELEASE);
  M3.run(RELEASE);
  M4.run(RELEASE);
}
