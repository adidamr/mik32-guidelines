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
  int path[] = {0, 90, 180, 90, 0};
  for (int i = 0; i < 5; i++) {
    myServo.write(path[i]);
    delay(700);
  }
  int angle = map(analogRead(POT_PIN), 0, 1023, 0, 180);
  myServo.write(angle);
  delay(500);
}
