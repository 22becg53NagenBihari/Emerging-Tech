#include <Servo.h>

const int LDR_PIN = A0;
const int SERVO_PIN = 9;
const float R_FIXED = 10000.0;  // 10kΩ resistor

Servo myServo;

int pos = 0;
int adcValue;
float vOut, rLDR, lux;
int speedDelay;

const float LUX_THRESHOLD = 50.0; // threshold for direction change

void setup() {
  myServo.attach(SERVO_PIN);
  myServo.write(pos);
  Serial.begin(9600);
}

void loop() {
  adcValue = analogRead(LDR_PIN);
  vOut = (adcValue / 1023.0) * 5.0;
  rLDR = R_FIXED * (5.0 / vOut - 1.0);
  lux = 500 / (rLDR / 1000.0); // rough lux approximation
  speedDelay = map(adcValue, 0, 1023, 5, 50);

  if (lux <= LUX_THRESHOLD) {
    Serial.println("Low Light → Clockwise Sweep");
    for (pos = 0; pos <= 180; pos++) {
      myServo.write(pos);
      Serial.print("LDR Lux: ");
      Serial.print(lux);
      Serial.print(" lx | Servo Angle: ");
      Serial.println(pos);
      delay(speedDelay);
    }
  } else {
    Serial.println("High Light → Counterclockwise Sweep");
    for (pos = 180; pos >= 0; pos--) {
      myServo.write(pos);
      Serial.print("LDR Lux: ");
      Serial.print(lux);
      Serial.print(" lx | Servo Angle: ");
      Serial.println(pos);
      delay(speedDelay);
    }
  }
}