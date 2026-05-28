#define CS_595 P0_8
#define DAT_595 P0_6
#define CLK_595 P0_7

const byte digits[] = {
  0b01011111,
  0b00000110,
  0b00111011,
  0b00101111,
  0b01100110,
  0b01101101,
  0b01111101,
  0b00000111,
  0b01111111,
  0b01101111
};

int currentDigit = 0;
unsigned long previousMillis = 0;
const long interval = 1000;

void showDigit(int value) {
  digitalWrite(CS_595, LOW);
  shiftOut(DAT_595, CLK_595, MSBFIRST, digits[value]);
  digitalWrite(CS_595, HIGH);
}

void setup() {
  pinMode(CS_595, OUTPUT);
  pinMode(DAT_595, OUTPUT);
  pinMode(CLK_595, OUTPUT);
  showDigit(0);
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    currentDigit++;
    if (currentDigit > 9) {
      currentDigit = 0;
    }
    showDigit(currentDigit);
  }
}
