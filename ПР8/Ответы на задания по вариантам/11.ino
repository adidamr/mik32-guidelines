#include <DHT.h>

#define DHTPIN P0_7
#define DHTTYPE DHT11

#define BUTTON_PIN P0_0
bool showTemperature = true;
int lastButtonState = HIGH;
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
    int buttonState = digitalRead(BUTTON_PIN);
    if (lastButtonState == HIGH && buttonState == LOW) showTemperature = !showTemperature;
    lastButtonState = buttonState;
    if (showTemperature) { Serial.print("Temperature: "); Serial.println(t); } else { Serial.print("Humidity: "); Serial.println(h); }
  }

  delay(2000);
}
