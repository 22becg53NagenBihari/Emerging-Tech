#include "RTC.h"
#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;
RTCTime currentTime;

// --- Custom 3x5 Font Definition ---
const uint8_t DIGIT_WIDTH = 3;
const uint8_t DIGIT_HEIGHT = 5;

// Font array: [digit][row] - Pixel patterns for 0-9
const uint8_t digit_patterns[10][DIGIT_HEIGHT] = {
  { 0b111, 0b101, 0b101, 0b101, 0b111 }, // 0
  { 0b010, 0b110, 0b010, 0b010, 0b111 }, // 1
  { 0b111, 0b001, 0b111, 0b100, 0b111 }, // 2
  { 0b111, 0b001, 0b111, 0b001, 0b111 }, // 3
  { 0b101, 0b101, 0b111, 0b001, 0b001 }, // 4
  { 0b111, 0b100, 0b111, 0b001, 0b111 }, // 5
  { 0b111, 0b100, 0b111, 0b101, 0b111 }, // 6
  { 0b111, 0b001, 0b001, 0b001, 0b001 }, // 7
  { 0b111, 0b101, 0b111, 0b101, 0b111 }, // 8
  { 0b111, 0b101, 0b111, 0b001, 0b111 }  // 9
};

// The frame buffer for the 8 rows x 12 columns LED matrix
byte frame[8][12] = {0};

// ---------------------------------------------------------------------------
// Helper functions
// ---------------------------------------------------------------------------

void clearFrame() {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 12; j++) {
      frame[i][j] = 0;
    }
  }
}

void drawDigit(int digit, int x, int y) {
  if (digit < 0 || digit > 9) return;
  for (int row = 0; row < DIGIT_HEIGHT; row++) {
    uint8_t pattern = digit_patterns[digit][row];
    for (int col = 0; col < DIGIT_WIDTH; col++) {
      if (pattern & (0b100 >> col)) {
        if ((y + row) < 8 && (x + col) < 12) {
          frame[y + row][x + col] = 1;
        }
      }
    }
  }
}

// ---------------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------------

void setup() {
  matrix.begin();
  RTC.begin();

  RTC.getTime(currentTime);

  if (currentTime.getYear() == 2000) {
    // Initialize RTC with compile date/time
    const char compileDate[] = __DATE__; // e.g., "Oct  9 2025"
    const char compileTime[] = __TIME__; // e.g., "12:24:00"

    int year, day, hour, minute, second;
    char monthStr[4];
    sscanf(compileDate, "%3s %d %d", monthStr, &day, &year);
    sscanf(compileTime, "%d:%d:%d", &hour, &minute, &second);

    Month month = Month::JANUARY;
    if (strcmp(monthStr, "Feb") == 0) month = Month::FEBRUARY;
    else if (strcmp(monthStr, "Mar") == 0) month = Month::MARCH;
    else if (strcmp(monthStr, "Apr") == 0) month = Month::APRIL;
    else if (strcmp(monthStr, "May") == 0) month = Month::MAY;
    else if (strcmp(monthStr, "Jun") == 0) month = Month::JUNE;
    else if (strcmp(monthStr, "Jul") == 0) month = Month::JULY;
    else if (strcmp(monthStr, "Aug") == 0) month = Month::AUGUST;
    else if (strcmp(monthStr, "Sep") == 0) month = Month::SEPTEMBER;
    else if (strcmp(monthStr, "Oct") == 0) month = Month::OCTOBER;
    else if (strcmp(monthStr, "Nov") == 0) month = Month::NOVEMBER;
    else if (strcmp(monthStr, "Dec") == 0) month = Month::DECEMBER;

    RTCTime compileTimeRTC(day, month, year, hour, minute, second,
                           DayOfWeek::THURSDAY, SaveLight::SAVING_TIME_INACTIVE);
    RTC.setTime(compileTimeRTC);
  }
}

// ---------------------------------------------------------------------------
// Loop
// ---------------------------------------------------------------------------

void loop() {
  RTC.getTime(currentTime);
  int h = currentTime.getHour();
  int m = currentTime.getMinutes();
  int s = currentTime.getSeconds();

  clearFrame();

  drawDigit(h / 10, 0, 1);
  drawDigit(h % 10, 3, 1);
  drawDigit(m / 10, 6, 1);
  drawDigit(m % 10, 9, 1);

  if (s % 2 == 0) {
    frame[2][5] = 1;
    frame[4][5] = 1;
  }

  matrix.renderBitmap(frame, 8, 12);
  delay(1000);
}