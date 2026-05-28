int led1 = P0_0;
int led2 = P0_1;
int buttonPin = P0_2;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  for (int value = 0; value <= 255; value += 5) {
    analogWrite(led1, value);
    analogWrite(led2, 255 - value);
    delay(20);
  }
  for (int value = 255; value >= 0; value -= 5) {
    analogWrite(led1, value);
    analogWrite(led2, 255 - value);
    delay(20);
  }
}
