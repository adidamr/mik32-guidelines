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

void buttonInterruptHandler() {
  buttonPressed = true;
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
  unsigned long now = millis();
  if (now - previousMillis >= mode == 0 ? 500 : 1000) {
    previousMillis = now;
    digitalWrite(LED_BLINK, !digitalRead(LED_BLINK));
  }

  if (buttonPressed) {
    buttonPressed = false;
    delay(50);
    if (digitalRead(BUTTON_PIN) == LOW) {
      mode = 1 - mode;
      Serial.println(mode == 0 ? "500 ms" : "1000 ms");
    }
    while (digitalRead(BUTTON_PIN) == LOW) {
      delay(10);
    }
  }
}
