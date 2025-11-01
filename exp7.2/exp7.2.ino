#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

#define DHTPIN 2
#define DHTTYPE DHT22  // DHT22 (AM2302) or DHT11

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHTPIN, DHTTYPE);

String location = "Emerging Lab";
String tempStr = "";
String humStr = "";
String scrollText = "";
int xPos = SCREEN_WIDTH;
int pauseCounter = 0;
bool showStatic = true;

void setup() {
  Serial.begin(9600);
  
  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  // Initialize DHT sensor
  dht.begin();
  
  display.clearDisplay();
  display.display();
  delay(2000);
}

void loop() {
  // Read temperature and humidity
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  // Check if any reads failed
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    tempStr = "Temp: Error";
    humStr = "Humidity: Error";
  } else {
    tempStr = "Temp: " + String(temperature, 1) + "°C";
    humStr = "Humidity: " + String(humidity, 1) + "%";
  }
  
  // Create the scrolling text
  scrollText = location + " - " + tempStr + " - " + humStr + "   ";
  
  // Display mode
  if (showStatic) {
    // Show static information for a few seconds
    display.clearDisplay();
    
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    
    // Display location
    display.setCursor(0, 0);
    display.println(location);
    
    // Display temperature
    display.setCursor(0, 20);
    display.println(tempStr);
    
    // Display humidity
    display.setCursor(0, 40);
    display.println(humStr);
    
    display.display();
    
    pauseCounter++;
    if (pauseCounter > 50) {  // Show static for about 5 seconds
      showStatic = false;
      pauseCounter = 0;
    }
  } else {
    // Scroll the combined text
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(xPos, 28);
    display.println(scrollText);
    display.display();
    
    xPos -= 2;  // Adjust scrolling speed
    
    // Reset position when text has scrolled completely
    if (xPos < -scrollText.length() * 6) {
      xPos = SCREEN_WIDTH;
      showStatic = true;  // Show static display again
    }
  }
  
  delay(100);
}