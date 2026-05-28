#include <DHT.h>

#define DHTPIN P0_7
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT11 read error");
  } else {
    if (h < 40) Serial.println("Low humidity"); else if (h > 70) Serial.println("High humidity"); else Serial.println("Normal humidity");
  }

  delay(2000);
}
