void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  int brightness;
  if (potValue <= 50) brightness = 0;
  else if (potValue >= 974) brightness = 255;
  else brightness = map(potValue, 51, 973, 1, 254);
  analogWrite(P0_0, brightness);
  delay(100);
}
