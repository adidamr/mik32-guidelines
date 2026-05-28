void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  int brightness = map(potValue, 0, 1023, 0, 255);
  int bars = map(brightness, 0, 255, 0, 20);
  analogWrite(P0_0, brightness);
  for (int i = 0; i < bars; i++) Serial.print("*");
  Serial.println();
  delay(100);
}
