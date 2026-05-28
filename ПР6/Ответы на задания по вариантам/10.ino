#include <LiquidCrystal.h>

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  static bool ledState = false;
  ledState = !ledState;
  digitalWrite(LED_BUILTIN, ledState);
  lcd.setCursor(0, 0); lcd.print("LED status:     ");
  lcd.setCursor(0, 1); lcd.print(ledState ? "ON              " : "OFF             ");
  delay(500);
}
