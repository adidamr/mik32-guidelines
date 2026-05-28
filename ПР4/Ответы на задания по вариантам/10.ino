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
  int adc = analogRead(POT_PIN);
  int angle;
  if (adc <= 50) angle = 0;
  else if (adc >= 974) angle = 180;
  else angle = map(adc, 51, 973, 1, 179);
  myServo.write(angle);
  delay(10);
}
