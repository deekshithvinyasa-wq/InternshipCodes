define echoPin 10
long duration;
float distance;
float avgDistance;
int samples = 5; // number of readings for averaging
void setup() {
Serial.begin(9600);
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
}
float getDistance() {
// Send ultrasonic pulse
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
// Read echo time
duration = pulseIn(echoPin, HIGH);
// Convert to distance in cm
distance = duration * 0.034 / 2;
return distance;
}
void loop() {
float sum = 0;
// Take multiple readings
for(int i = 0; i < samples; i++) {
sum += getDistance();
delay(50);
}
// Calculate average distance
avgDistance = sum / samples;
Serial.print("Average Distance: ");
Serial.print(avgDistance);
Serial.println(" cm");
// Calibration check message
if(avgDistance < 100) {
Serial.println("Object Detected (Within Range)");
} else {
Serial.println("No Object Nearby");
}
Serial.println("----------------------");
delay(1000);
}