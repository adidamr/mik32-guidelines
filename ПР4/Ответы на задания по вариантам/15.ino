#include <Servo.h>

#define POT_PIN P0_7
#define SERVO_PIN P0_5
#define BUTTON_PIN P0_2
#define LED_PIN P0_0
#define POT2_PIN P0_6

Servo myServo;

void setup() {
  Serial.begin(9600);
  myServo.attach(SERVO_PIN);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(P0_3, INPUT_PULLUP);
}

void loop() {
  static int angle = 90;
  if (digitalRead(P0_2) == LOW) angle--;
  if (digitalRead(P0_3) == LOW) angle++;
  angle = constrain(angle, 0, 180);
  myServo.write(angle);
  delay(30);
}
