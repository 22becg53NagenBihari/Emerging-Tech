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

// Colon pattern (3x5 style)
const uint8_t colon_pattern[5] = {
  0b000,
  0b010,
  0b000,
  0b010,
  0b000
};

// ---------------------------------------------------------------------------
// Helper functions
// ---------------------------------------------------------------------------

void drawCharToBuffer(uint8_t buffer[][100], char c, int x) {
  // Draws a single character (digit or ':') to large buffer
  const uint8_t *pattern;
  if (c >= '0' && c <= '9') {
    pattern = digit_patterns[c - '0'];
  } else if (c == ':') {
    pattern = colon_pattern;
  } else {
    return; // unsupported character
  }

  for (int row = 0; row < DIGIT_HEIGHT; row++) {
    uint8_t line = pattern[row];
    for (int col = 0; col < DIGIT_WIDTH; col++) {
      if (line & (0b100 >> col)) {
        buffer[row + 1][x + col] = 1; // center vertically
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
    const char compileDate[] = __DATE__;
    const char compileTime[] = __TIME__;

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

  char timeStr[9];
  sprintf(timeStr, "%02d:%02d:%02d", h, m, s);

  // --- Build a large off-screen buffer ---
  const int BUFFER_WIDTH = 100;
  uint8_t scrollBuffer[8][BUFFER_WIDTH] = {0};

  // Draw each character spaced by 1 column
  int x = 0;
  for (int i = 0; i < 8; i++) {
    drawCharToBuffer(scrollBuffer, timeStr[i], x);
    x += DIGIT_WIDTH + 1; // spacing
  }
  int totalWidth = x;

  // --- Scroll across the matrix ---
  for (int offset = 0; offset < totalWidth - 11; offset++) {
    byte frame[8][12] = {0};
    for (int row = 0; row < 8; row++) {
      for (int col = 0; col < 12; col++) {
        frame[row][col] = scrollBuffer[row][col + offset];
      }
    }

    matrix.renderBitmap(frame, 8, 12);
    delay(200);
  }
}
