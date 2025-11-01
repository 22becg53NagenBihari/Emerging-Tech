#include <Servo.h>

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;

Servo myServo;

long duration;
int distance;
int angle = 0;        // starting angle
int step = 1;         // small step for slow rotation

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myServo.attach(servoPin);
  Serial.begin(9600);
}
void loop() {
  distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 15) {
    // rotate slowly
    angle += step;
    if (angle >= 180 || angle <= 0) {
      step = -step;   // reverse direction at edges
    }
    myServo.write(angle);
    delay(20);        // adjust speed: larger delay = slower rotation
  } else {
    // stop rotation
    myServo.write(angle);  // hold current position
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  int dist = duration * 0.034 / 2;
  return dist;
}
