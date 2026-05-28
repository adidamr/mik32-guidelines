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
    if (t < 20) Serial.println("Low temperature"); else if (t > 28) Serial.println("High temperature"); else Serial.println("Normal temperature");
  }

  delay(2000);
}
