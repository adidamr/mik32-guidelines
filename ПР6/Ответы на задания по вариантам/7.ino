#include <LiquidCrystal.h>

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  
}

void loop() {
  const char text[] = "Hello from MIK32";
  for (int pos = 0; pos <= 16; pos++) {
    lcd.clear();
    lcd.setCursor(pos, 0);
    lcd.print(text);
    delay(300);
  }
}
