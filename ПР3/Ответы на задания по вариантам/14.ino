void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  int brightness = potValue * 255L / 1023;
  analogWrite(P0_0, brightness);
  delay(100);
}
