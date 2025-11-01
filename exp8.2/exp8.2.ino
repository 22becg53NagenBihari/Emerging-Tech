#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

#define LED_PIN 2   // Built-in LED on most ESP32 boards (GPIO2)

void setup() {
  Serial.begin(115200);
  Serial.println("Initializing Bluetooth...");
  SerialBT.begin("ESP32_BT_Device");
  Serial.println("Bluetooth ready. Connect to 'ESP32_BT_Device'");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);  // Start with LED OFF
}

void loop() {
  if (SerialBT.available()) {
    String incoming = SerialBT.readStringUntil('\n');
    incoming.trim();  // Remove spaces/newline
    incoming.toUpperCase();  // Convert to uppercase for case-insensitive comparison

    Serial.print("Received via Bluetooth: ");
    Serial.println(incoming);

    if (incoming == "ON") {
      digitalWrite(LED_PIN, HIGH);
      SerialBT.println("LED is ON");
      Serial.println("LED turned ON");
    } 
    else if (incoming == "OFF") {
      digitalWrite(LED_PIN, LOW);
      SerialBT.println("LED is OFF");
      Serial.println("LED turned OFF");
    } 
    else {
      SerialBT.println("Unknown command. Send ON or OFF.");
      Serial.println("Unknown command received.");
    }
  }

  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    SerialBT.println(msg);
    Serial.print("Sent via Bluetooth: ");
    Serial.println(msg);
  }
}