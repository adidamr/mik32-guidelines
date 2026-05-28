int led1 = P0_0;
int led2 = P0_1;
int buttonPin = P0_2;

int countValue = 0;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  digitalWrite(led1, bitRead(countValue, 0));
  digitalWrite(led2, bitRead(countValue, 1));
  countValue = (countValue + 1) % 4;
  delay(1000);
}
