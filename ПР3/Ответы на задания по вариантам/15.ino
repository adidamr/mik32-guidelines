void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  static int lastValue = -1000;
  int brightness = map(potValue, 0, 1023, 0, 255);
  analogWrite(P0_0, brightness);
  if (abs(potValue - lastValue) > 10) {
    Serial.println("Brightness changed");
    lastValue = potValue;
  }
  delay(100);
}
