#include <ESP32Servo.h>
// ---------------- MOTOR DRIVER ----------------
#define ENA 14
#define IN1 27
#define IN2 26
#define IN3 25
#define IN4 33
#define ENB 32
// ---------------- ULTRASONIC ----------------
#define TRIG 5
#define ECHO 18
// ---------------- SERVO & BUZZER ----------------
#define SERVO_PIN 13
#define BUZZER 12
Servo servo;
// ---------------- SETUP ----------------
void setup() {
Serial.begin(115200);
// Motor pins
pinMode(ENA, OUTPUT);
pinMode(ENB, OUTPUT);
pinMode(IN1, OUTPUT);
pinMode(IN2, OUTPUT);
pinMode(IN3, OUTPUT);
pinMode(IN4, OUTPUT);
// Enable motors (IMPORTANT FIX)
digitalWrite(ENA, HIGH);
digitalWrite(ENB, HIGH);
// Sensor pins
pinMode(TRIG, OUTPUT);
pinMode(ECHO, INPUT);
// Buzzer
pinMode(BUZZER, OUTPUT);
// Servo
servo.attach(SERVO_PIN);
servo.write(90);
}
// ---------------- DISTANCE ----------------
int getDistance() {
digitalWrite(TRIG, LOW);
delayMicroseconds(2);
digitalWrite(TRIG, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG, LOW);
long duration = pulseIn(ECHO, HIGH, 30000);
if (duration == 0) return 999;
return duration * 0.034 / 2;
}
// ---------------- MOTOR CONTROL ----------------
// (Same as your working test logic)
void forward() {
digitalWrite(IN1, HIGH);
digitalWrite(IN2, LOW);
digitalWrite(IN3, HIGH);
digitalWrite(IN4, LOW);
}
void backward() {
digitalWrite(IN1, LOW);
digitalWrite(IN2, HIGH);
digitalWrite(IN3, LOW);
digitalWrite(IN4, HIGH);
}
void stopBot() {
digitalWrite(IN1, LOW);
digitalWrite(IN2, LOW);
digitalWrite(IN3, LOW);
digitalWrite(IN4, LOW);
}
void leftTurn() {
digitalWrite(IN1, LOW);
digitalWrite(IN2, HIGH);
digitalWrite(IN3, HIGH);
digitalWrite(IN4, LOW);
delay(450);
stopBot();
}
void rightTurn() {
digitalWrite(IN1, HIGH);
digitalWrite(IN2, LOW);
digitalWrite(IN3, LOW);
digitalWrite(IN4, HIGH);
delay(450);
stopBot();
}
// ---------------- MAIN LOOP ----------------
void loop() {
// Look forward
servo.write(90);
delay(200);
int front = getDistance();
Serial.print("Front: ");
Serial.println(front);
// Obstacle detected
if (front < 40) {
stopBot();
// Buzzer alert
digitalWrite(BUZZER, HIGH);
delay(300);
digitalWrite(BUZZER, LOW);
// Scan LEFT
servo.write(150);
delay(400);
int leftD = getDistance();
// Scan RIGHT
servo.write(30);
delay(400);
int rightD = getDistance();
servo.write(90);
Serial.print("Left: ");
Serial.println(leftD);
Serial.print("Right: ");
Serial.println(rightD);
// Decision
if (leftD > rightD) {
leftTurn();
} else {
rightTurn();
}
} else {
forward();
}
}