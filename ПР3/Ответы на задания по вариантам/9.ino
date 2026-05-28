void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  int percent = map(potValue, 0, 1023, 0, 10) * 10;
  int brightness = map(percent, 0, 100, 0, 255);
  analogWrite(P0_0, brightness);
  Serial.print("Brightness %: ");
  Serial.println(percent);
  delay(100);
}
