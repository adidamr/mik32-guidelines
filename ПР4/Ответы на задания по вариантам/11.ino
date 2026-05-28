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
  
}

void loop() {
  static int currentAngle = 0;
  int target = map(analogRead(POT_PIN), 0, 1023, 0, 180);
  int speedDelay = map(analogRead(POT2_PIN), 0, 1023, 5, 50);
  if (currentAngle < target) currentAngle++;
  if (currentAngle > target) currentAngle--;
  myServo.write(currentAngle);
  delay(speedDelay);
}
