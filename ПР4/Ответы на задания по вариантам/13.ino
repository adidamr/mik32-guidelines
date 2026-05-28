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
  long sum = 0;
  for (int i = 0; i < 5; i++) {
    sum += analogRead(POT_PIN);
    delay(5);
  }
  int angle = map(sum / 5, 0, 1023, 0, 180);
  myServo.write(angle);
  delay(10);
}
