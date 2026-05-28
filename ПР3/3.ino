void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  int brightness;

  if (potValue < 20) {
    brightness = 0;
  } else {
    brightness = map(potValue, 20, 1023, 30, 255);
  }

  analogWrite(P0_0, brightness);
  Serial.print("Potentiometer: ");
  Serial.println(potValue);
  delay(100);
}
