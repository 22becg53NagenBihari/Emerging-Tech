int segPins[8] = {2, 3, 4, 5, 6, 7, 8, 9};
byte digits[10][8] = {
  {0,0,0,0,0,0,1,0},
  {1,0,0,1,1,1,1,0},
  {0,0,1,0,0,1,0,0},
  {0,0,0,0,1,1,0,0},
  {1,0,0,1,1,0,0,0},
  {0,1,0,0,1,0,0,0},
  {0,1,0,0,0,0,0,0},
  {0,0,0,1,1,1,1,0},
  {0,0,0,0,0,0,0,0},
  {0,0,0,0,1,0,0,0}
};
void setup() {
  for(int i = 0; i < 8; i++) pinMode(segPins[i], OUTPUT);
}
void loop() {
  for(int num = 0; num < 10; num++) {
    displayDigit(num);
    delay(1000);
  }
}
void displayDigit(int num) {
  for(int i = 0; i < 8; i++) {
    digitalWrite(segPins[i], digits[num][i]);
  }
}