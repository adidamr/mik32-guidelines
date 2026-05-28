#include <DHT.h>

#define DHTPIN P0_7
#define DHTTYPE DHT11

#define LED_PIN P0_0
const float HUM_LIMIT = 70.0;
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT11 read error");
  } else {
    digitalWrite(LED_PIN, h > HUM_LIMIT); Serial.println(h);
  }

  delay(2000);
}
