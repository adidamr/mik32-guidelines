int led1 = P0_0;
int led2 = P0_1;
int buttonPin = P0_2;

unsigned long lastLed1 = 0;
unsigned long lastLed2 = 0;
bool state1 = false;
bool state2 = false;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  unsigned long now = millis();
  if (now - lastLed1 >= 300) {
    lastLed1 = now;
    state1 = !state1;
    digitalWrite(led1, state1);
  }
  if (now - lastLed2 >= 700) {
    lastLed2 = now;
    state2 = !state2;
    digitalWrite(led2, state2);
  }
}
