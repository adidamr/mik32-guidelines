#include <LiquidCrystal.h>

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  
}

void loop() {
  lcd.setCursor(5, 0); lcd.print("HELLO");
  lcd.setCursor(5, 1); lcd.print("MIK32");
  while (true) {}
}
