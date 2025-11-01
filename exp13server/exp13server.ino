#include <WiFiS3.h>

// ====== CONFIGURE THESE ======
const char* ssid = "KHUNI-TITLI";
const char* password = "7ratik77";
const int port = 80;                 // TCP port for client connections

// Static IP settings
IPAddress local_IP(10, 140, 159, 102); // Server's fixed IP
IPAddress gateway(10, 140, 159, 1);    // Router gateway
IPAddress subnet(255, 255, 255, 0);    // Subnet mask
// =============================

WiFiServer server(port);

void setup() {
  Serial.begin(115200);
  // while (!Serial); // optional

  Serial.println("Starting server...");

  // Configure static IP (no return value)
  WiFi.config(local_IP, gateway, subnet);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi!");

  // Print the server's static IPv4 address
  IPAddress ip = WiFi.localIP();
  Serial.print("Server IPv4 Address: ");
  Serial.println(ip);

  // Start server
  server.begin();
  Serial.println("Server started, waiting for clients...");
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    Serial.print("Client connected from IP: ");
    Serial.println(client.remoteIP());

    while (client.connected()) {
      if (client.available()) {
        String message = client.readStringUntil('\n');
        message.trim();
        if (message.length() > 0) {
          Serial.print("Received: ");
          Serial.println(message);
        }
      }
    }

    Serial.println("Client disconnected.");
  }
}