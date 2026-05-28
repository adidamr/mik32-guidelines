#include <LiquidCrystal.h>

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  
}

void loop() {
  const char *messages[] = {"Message 1", "Message 2", "Message 3", "Message 4"};
  static int index = 0;
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(messages[index]);
  index = (index + 1) % 4;
  delay(2000);
}
