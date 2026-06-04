#include <EEPROM.h>

#define LED_BLINK P0_0
#define LED_CONTROL P0_1
#define BUTTON_PIN BTN_BUILTIN
#define EEPROM_ADDR 0

volatile bool ledState = false;
volatile bool buttonPressed = false;
unsigned long previousMillis = 0;
const unsigned long interval = 500;

void buttonInterruptHandler() {
  buttonPressed = true;
}

void setup() {
  pinMode(LED_BLINK, OUTPUT);
  pinMode(LED_CONTROL, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  EEPROM.begin();

  int interruptNum = digitalPinToInterrupt(BUTTON_PIN);
  if (interruptNum != NOT_AN_INTERRUPT) {
    attachInterrupt(interruptNum, buttonInterruptHandler, FALLING);
    Serial.println("Interrupt configured");
  } else {
    Serial.println("Button does not support interrupts");
  }

  ledState = false;
  digitalWrite(LED_CONTROL, LOW);
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    digitalWrite(LED_BLINK, !digitalRead(LED_BLINK));
  }

  if (buttonPressed) {
    buttonPressed = false;
    delay(50);
    if (digitalRead(BUTTON_PIN) == LOW) {
      ledState = !ledState;
      digitalWrite(LED_CONTROL, ledState ? HIGH : LOW);
      Serial.println(ledState ? "LED P0_1 is ON" : "LED P0_1 is OFF");
    }
    while (digitalRead(BUTTON_PIN) == LOW) {
      delay(10);
    }
  }
}
