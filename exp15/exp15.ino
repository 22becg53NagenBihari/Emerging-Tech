#include <WiFiS3.h>

char ssid[] = "KHUNI-TITLI";       // your WiFi name
char pass[] = "DHINKA CHIKA";   // your WiFi password

const char* server = "api.thingspeak.com";
String readAPIKey = "XP83UWHNZSSCJ9BT";     // your ThingSpeak Read API Key
String channelID = "3135197";        // your ThingSpeak Channel ID

WiFiClient client;

void setup() {
  Serial.begin(9600);
  Serial.println("Connecting to WiFi...");
  
  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  
  Serial.println("\nWiFi Connected!");
  delay(2000);
}

void loop() {
  retrieveFromThingSpeak();
  delay(15000);   // fetch every 15 seconds
}

void retrieveFromThingSpeak() {
  if (client.connect(server, 80)) {
    String url = "/channels/" + channelID + "/feeds/last.json?api_key=" + readAPIKey;

    client.print(String("GET ") + url + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Connection: close\r\n\r\n");

    delay(1000);

    String response = "";
    while (client.available()) {
      response += client.readStringUntil('\n');
    }

    // Print full response (optional)
    Serial.println("\n--- ThingSpeak Response ---");
    Serial.println(response);
    Serial.println("---------------------------");

    // Extract temperature and humidity (Field1 and Field2)
    int field1Index = response.indexOf("\"field1\":\"");
    int field2Index = response.indexOf("\"field2\":\"");
    
    if (field1Index > 0 && field2Index > 0) {
      String temperature = response.substring(field1Index + 10, response.indexOf("\"", field1Index + 10));
      String humidity = response.substring(field2Index + 10, response.indexOf("\"", field2Index + 10));
      
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println(" °C");

      Serial.print("Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");
    } else {
      Serial.println("Error: Could not parse data.");
    }
  } else {
    Serial.println("Connection to ThingSpeak failed.");
  }

  client.stop();
}