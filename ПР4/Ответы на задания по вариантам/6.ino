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
  static Servo servo2;
  static bool attached = false;
  if (!attached) {
    servo2.attach(P0_4);
    attached = true;
  }
  myServo.write(map(analogRead(POT_PIN), 0, 1023, 0, 180));
  servo2.write(map(analogRead(POT2_PIN), 0, 1023, 0, 180));
  delay(10);
}
