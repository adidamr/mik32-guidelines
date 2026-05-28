int led1 = P0_0;
int led2 = P0_1;
int buttonPin = P0_2;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  digitalWrite(led1, HIGH);
  digitalWrite(led2, LOW);
  delay(3000);
  digitalWrite(led1, LOW);
  for (int i = 0; i < 3; i++) {
    digitalWrite(led2, HIGH);
    delay(300);
    digitalWrite(led2, LOW);
    delay(300);
  }
}
