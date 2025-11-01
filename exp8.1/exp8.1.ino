#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(115200);
  Serial.println("Initializing Bluetooth...");
  SerialBT.begin("ESP32_BT_Device");  // Change device name if you want
  Serial.println("Bluetooth ready. Connect to 'ESP32_BT_Device'");
}

void loop() {
  if (SerialBT.available()) {
    String incoming = SerialBT.readStringUntil('\n');
    Serial.print("Received via Bluetooth: ");
    Serial.println(incoming);
  }

  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    SerialBT.println(msg);
    Serial.print("Sent via Bluetooth: ");
    Serial.println(msg);
  }
}