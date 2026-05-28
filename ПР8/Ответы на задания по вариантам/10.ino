#include <DHT.h>

#define DHTPIN P0_7
#define DHTTYPE DHT11

#define LED_LOW P0_0
#define LED_HIGH P0_1
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(LED_LOW, OUTPUT); pinMode(LED_HIGH, OUTPUT);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT11 read error");
  } else {
    digitalWrite(LED_LOW, h < 40); digitalWrite(LED_HIGH, h > 70); Serial.println(h);
  }

  delay(2000);
}
