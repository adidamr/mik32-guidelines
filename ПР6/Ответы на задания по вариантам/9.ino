#include <LiquidCrystal.h>

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  
}

void loop() {
  static int value = 0;
  lcd.setCursor(0, 0); lcd.print("Counter:        ");
  lcd.setCursor(0, 1); lcd.print("                ");
  lcd.setCursor(0, 1); lcd.print(value);
  value = (value + 1) % 100;
  delay(500);
}
