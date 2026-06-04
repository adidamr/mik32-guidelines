#include <EEPROM.h>

const uint8_t ledPins[8] = {P0_0, P0_1, P0_2, P0_3, P0_4, P0_8, P0_9, P0_7};
#define EEPROM_ADDR 0

uint8_t ledState = 0;

void updateLeds() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(ledPins[i], (ledState >> i) & 1);
  }
}

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  Serial.begin(9600);
  EEPROM.begin();
  ledState = EEPROM.read(EEPROM_ADDR);
  updateLeds();
  Serial.println("Enter 8 bits, for example 10101010:");
}

void loop() {
  if (Serial.available() >= 8) {
    String bits = Serial.readString();
    bits.trim();

    if (bits.length() >= 8) {
      uint8_t newState = 0;
      for (int i = 0; i < 8; i++) {
        if (bits.charAt(i) == '1') {
          newState |= (1 << (7 - i));
        }
      }

      ledState = newState;
      updateLeds();
      EEPROM.write(EEPROM_ADDR, ledState);

      Serial.print("Set: ");
      Serial.println(bits.substring(0, 8));
    }
  }
}
