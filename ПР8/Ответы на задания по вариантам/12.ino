#include <DHT.h>

#define DHTPIN P0_7
#define DHTTYPE DHT11

#define BUTTON_PIN P0_0
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT11 read error");
  } else {
    if (digitalRead(BUTTON_PIN) == LOW) { Serial.print("Temperature: "); Serial.print(t); Serial.print(" C, Humidity: "); Serial.print(h); Serial.println(" %"); }
  }

  delay(2000);
}
