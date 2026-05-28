void setup() {
  Serial.begin(9600);
  pinMode(P0_0, OUTPUT);
  pinMode(P0_7, INPUT);
  analogReadResolution(10);
}

void loop() {
  int potValue = analogRead(P0_7);
  int brightness = map(potValue, 0, 1023, 0, 255);
  float voltage = potValue * 3.3 / 1023.0;
  analogWrite(P0_0, brightness);
  Serial.print("ADC: "); Serial.print(potValue);
  Serial.print(" PWM: "); Serial.print(brightness);
  Serial.print(" Voltage: "); Serial.println(voltage);
  delay(100);
}
