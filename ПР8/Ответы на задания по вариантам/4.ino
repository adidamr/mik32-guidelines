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
    Serial.print("C: "); Serial.print(t); Serial.print(" F: "); Serial.println(t * 9.0 / 5.0 + 32.0);
  }

  delay(2000);
}
