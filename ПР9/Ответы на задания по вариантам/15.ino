#include <EEPROM.h>

#define LED_BLINK P0_0
#define LED_CONTROL P0_1
#define BUTTON_PIN BTN_BUILTIN
#define EEPROM_ADDR 0

volatile bool buttonPressed = false;
volatile bool ledState = false;
unsigned long previousMillis = 0;
unsigned long ledOnUntil = 0;
int pressCount = 0;
int mode = 0;
volatile unsigned long buttonDownAt = 0;

void buttonInterruptHandler() {
  buttonPressed = true;
  buttonDownAt = millis();
}

void setup() {
  Serial.begin(9600);
  EEPROM.begin();
  pinMode(LED_BLINK, OUTPUT);
  pinMode(LED_CONTROL, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  int interruptNum = digitalPinToInterrupt(BUTTON_PIN);
  if (interruptNum != NOT_AN_INTERRUPT) {
    attachInterrupt(interruptNum, buttonInterruptHandler, FALLING);
  }
}

void loop() {
  if (buttonPressed) {
    buttonPressed = false;
    delay(50);
    if (digitalRead(BUTTON_PIN) == LOW) {
      digitalWrite(LED_CONTROL, HIGH);
      while (digitalRead(BUTTON_PIN) == LOW) {
        if (millis() - buttonDownAt > 1000) {
          digitalWrite(LED_BLINK, LOW);
          digitalWrite(LED_CONTROL, LOW);
        }
        delay(10);
      }
    }
  }
}
