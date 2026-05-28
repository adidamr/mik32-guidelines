#include <Servo.h>

#define POT_PIN P0_7
#define SERVO_PIN P0_5

Servo myServo;

void setup() {
  myServo.attach(SERVO_PIN);
}

void loop() {
  int adc = analogRead(POT_PIN);
  int angle = map(adc, 0, 1023, 0, 180);
  myServo.write(angle);
  delay(10);
}
