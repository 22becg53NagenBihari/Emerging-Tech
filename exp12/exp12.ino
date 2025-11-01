int segPins[7] = {2,3,4,5,6,7,8};
int digitPins[2] = {10,11};

byte numbers[10][7] = {
  {0,0,0,0,0,0,1}, 
  {1,0,0,1,1,1,1},
  {0,0,1,0,0,1,0},
  {0,0,0,0,1,1,0},
  {1,0,0,1,1,0,0},
  {0,1,0,0,1,0,0},
  {0,1,0,0,0,0,0},
  {0,0,0,1,1,1,1},
  {0,0,0,0,0,0,0},
  {0,0,0,0,1,0,0}
};

int count = 0;
bool up = true;

void setup() {
  for(int i=0;i<7;i++) pinMode(segPins[i],OUTPUT);
  for(int i=0;i<2;i++) pinMode(digitPins[i],OUTPUT);
}

void loop() {
  for(int t=0;t<200;t++) {
    showNumber(count);
    delay(2);
  }
  if(up) count++;
  else count--;
  if(count>99) {count=99; up=false;}
  if(count<0)  {count=0;  up=true;}
}

void showNumber(int num) {
  int ones = num % 10;
  int tens = num / 10;

  digitalWrite(digitPins[0], HIGH);
  displayDigit(tens);
  delay(2);
  digitalWrite(digitPins[0], LOW);

  digitalWrite(digitPins[1], HIGH);
  displayDigit(ones);
  delay(2);
  digitalWrite(digitPins[1], LOW);
}

void displayDigit(int n) {
  for(int i=0;i<7;i++) {
    digitalWrite(segPins[i], numbers[n][i]);
  }
}