#define TRIG_PIN P0_0
#define ECHO_PIN P0_1

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
}

void loop() {
  unsigned long t;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIG_PIN, LOW);

  t = pulseIn(ECHO_PIN, HIGH, 50000);
  Serial.print("t = ");
  Serial.println(t);

  if (t > 10) {
    Serial.print("cm = ");
    Serial.println(t / 58.0);
  }

  delay(500);
}
