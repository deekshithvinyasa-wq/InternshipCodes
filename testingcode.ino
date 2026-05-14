// ---------------- MOTOR DRIVER PINS ----------------
// Motor A (Left Motors)
int IN1 = 8;
int IN2 = 9;
// Motor B (Right Motors)
int IN3 = 10;
int IN4 = 11;
// Enable Pins (Speed Control)
int ENA = 5;
int ENB = 6;
int forwardSpeed = 120;
int turnSpeed = 140;
void setup() {
Serial.begin(9600);
pinMode(IN1, OUTPUT);
pinMode(IN2, OUTPUT);
pinMode(IN3, OUTPUT);
pinMode(IN4, OUTPUT);
pinMode(ENA, OUTPUT);
pinMode(ENB, OUTPUT);
stopMotors();
Serial.println("Robot Ready");
}
void loop() {
if (Serial.available() > 0) {
char command = Serial.read();
switch (command) {
case 'F':
moveForward();
break;
case 'L':
turnLeft();
break;
case 'R':
turnRight();
break;
case 'S':
stopMotors();
break;
default:
stopMotors();
break;
}
}
}
// ---------- FORWARD ----------
void moveForward() {
 analogWrite(ENA, forwardSpeed);
 analogWrite(ENB, forwardSpeed);
 digitalWrite(IN1, HIGH);
 digitalWrite(IN2, LOW);
 digitalWrite(IN3, HIGH);
 digitalWrite(IN4, LOW);
}
// ---------- LEFT TURN ----------
void turnLeft() {
 analogWrite(ENA, turnSpeed);
 analogWrite(ENB, turnSpeed);
 // Left motor backward
 digitalWrite(IN1, LOW);
 digitalWrite(IN2, HIGH);
 // Right motor forward
 digitalWrite(IN3, HIGH);
 digitalWrite(IN4, LOW);
}
// ---------- RIGHT TURN ----------
void turnRight() {
 analogWrite(ENA, turnSpeed);
 analogWrite(ENB, turnSpeed);
 // Left motor forward
 digitalWrite(IN1, HIGH);
 digitalWrite(IN2, LOW);
 // Right motor backward
 digitalWrite(IN3, LOW);
 digitalWrite(IN4, HIGH);
}
// ---------- STOP ----------