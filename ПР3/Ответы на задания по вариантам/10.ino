void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  long sum = 0;
  for (int i = 0; i < 5; i++) {
    sum += analogRead(P0_7);
    delay(5);
  }
  potValue = sum / 5;
  int brightness = map(potValue, 0, 1023, 0, 255);
  analogWrite(P0_0, brightness);
  delay(100);
}
