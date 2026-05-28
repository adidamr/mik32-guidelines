#include <LiquidCrystal.h>

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  
}

void loop() {
  lcd.setCursor(0, 0); lcd.print("A =             ");
  lcd.setCursor(0, 1); lcd.print("                ");
  lcd.setCursor(0, 1); lcd.print(analogRead(P0_7));
  delay(500);
}
