#include <LiquidCrystal.h>

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  pinMode(P0_7, INPUT_PULLUP);
}

void loop() {
  static int count = 0;
  static int lastState = HIGH;
  int state = digitalRead(P0_7);
  if (lastState == HIGH && state == LOW) count++;
  lastState = state;
  lcd.setCursor(0, 0); lcd.print("Press button    ");
  lcd.setCursor(0, 1); lcd.print("Count:          ");
  lcd.setCursor(7, 1); lcd.print(count);
  delay(50);
}
