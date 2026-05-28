#include <LiquidCrystal.h>
#include <DHT.h>

#define DHTPIN P0_7
#define DHTTYPE DHT11

LiquidCrystal lcd(P0_0, P0_1, P0_2, P0_3, P0_4, P0_5);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.begin(16, 2); lcd.clear();
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT11 read error");
  } else {
    lcd.setCursor(0, 0); lcd.print("Temperature:    "); lcd.setCursor(0, 1); lcd.print("                "); lcd.setCursor(0, 1); lcd.print(t);
  }

  delay(2000);
}
