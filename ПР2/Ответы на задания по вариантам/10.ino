int led1 = P0_0;
int led2 = P0_1;
int buttonPin = P0_2;

void setup() {
  Serial.begin(9600);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    if (command == '1') {
      digitalWrite(led1, HIGH);
      digitalWrite(led2, LOW);
    } else if (command == '2') {
      digitalWrite(led1, LOW);
      digitalWrite(led2, HIGH);
    } else if (command == '0') {
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
    }
  }
}
