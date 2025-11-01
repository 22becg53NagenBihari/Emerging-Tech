int sensorPin = 2;     // IR sensor output pin
int greenLed = 12;     // Green LED pin
int redLed = 13;       // Red LED pin
int sensorValue = 0;   // Store sensor reading

void setup() {
  pinMode(sensorPin, INPUT); 
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  Serial.begin(9600);

  // Green light ON by default
  digitalWrite(greenLed, HIGH);
  digitalWrite(redLed, LOW);
}

void loop() {
  sensorValue = digitalRead(sensorPin);

  if (sensorValue == LOW) {
    // Obstacle detected
    digitalWrite(greenLed, LOW);   // Turn OFF green
    digitalWrite(redLed, HIGH);    // Turn ON red
    Serial.println("Obstacle Detected!");
  } else {
    // No obstacle
    digitalWrite(greenLed, HIGH);  // Turn ON green
    digitalWrite(redLed, LOW);     // Turn OFF red
    Serial.println("No Obstacle");
  }

  delay(100);
}