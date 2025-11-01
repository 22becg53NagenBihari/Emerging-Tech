#include <WiFiS3.h>
#include "DHT.h"

// ---- WiFi Credentials ----
const char* ssid = "Redmi Note 11 Pro+ 5G";
const char* password = "sai12345";

// ---- ThingSpeak Details ----
const char* server = "api.thingspeak.com";
String apiKey = "JV1PZ5NQNA0ZOQZL"; // Replace with your Write API Key

// ---- DHT Sensor Configuration ----
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ---- WiFi Client ----
WiFiClient client;

unsigned long lastSendTime = 0;   // For ThingSpeak update timing
const unsigned long sendInterval = 20000; // Send every 20 seconds

void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(2000);

  Serial.println("====================================");
  Serial.println("   DHT Sensor + ThingSpeak Monitor  ");
  Serial.println("====================================");
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("✅ WiFi Connected Successfully!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.println("------------------------------------");
}

void loop() {
  // Read sensor values every loop (approx every 1 sec)
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("❌ Failed to read from DHT sensor!");
    delay(1000);
    return;
  }

  // Print live values every second
  Serial.print("🌡 Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C\t");
  Serial.print("💧 Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Send data to ThingSpeak every 20 seconds
  if (millis() - lastSendTime >= sendInterval) {
    lastSendTime = millis(); // update timer

    if (client.connect(server, 80)) {
      String postData = "api_key=" + apiKey +
                        "&field1=" + String(temperature) +
                        "&field2=" + String(humidity);

      client.println("POST /update HTTP/1.1");
      client.println("Host: api.thingspeak.com");
      client.println("Connection: close");
      client.println("Content-Type: application/x-www-form-urlencoded");
      client.print("Content-Length: ");
      client.println(postData.length());
      client.println();
      client.print(postData);

      Serial.println("📡 Data sent to ThingSpeak!");
    } else {
      Serial.println("⚠ Failed to connect to ThingSpeak.");
    }

    client.stop();
    Serial.println("------------------------------------");
  }

  delay(1000); // Print sensor data every 1 second
}