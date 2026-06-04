#include <EEPROM.h>

const uint8_t ledPins[8] = {P0_0, P0_1, P0_2, P0_3, P0_4, P0_8, P0_9, P0_7};
#define EEPROM_ADDR 0
#define EEPROM_ADDR_2 1

uint8_t ledState = 0;
int activeLed = 0;
int blinkLed = -1;
bool blinkState = false;
unsigned long previousMillis = 0;
unsigned long lastCommandMillis = 0;

void updateLeds() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(ledPins[i], (ledState >> i) & 1);
  }
}

String stateToBits() {
  String bits = "";
  for (int i = 7; i >= 0; i--) {
    bits += ((ledState >> i) & 1) ? '1' : '0';
  }
  return bits;
}

bool parseBits(String bits, uint8_t &value) {
  bits.trim();
  if (bits.length() < 8) return false;
  value = 0;
  for (int i = 0; i < 8; i++) {
    char c = bits.charAt(i);
    if (c == '1') value |= (1 << (7 - i));
    else if (c != '0') return false;
  }
  return true;
}

void saveState(uint8_t address = EEPROM_ADDR) {
  EEPROM.write(address, ledState);
}

void applyState(uint8_t value, bool save = true) {
  ledState = value;
  updateLeds();
  if (save) saveState();
}

void setup() {
  Serial.begin(9600);
  EEPROM.begin();
  for (int i = 0; i < 8; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
  ledState = EEPROM.read(EEPROM_ADDR);
  updateLeds();
  lastCommandMillis = millis();
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readString();
    command.trim();
    uint8_t value;
    if (command == "state1") {
      applyState(EEPROM.read(EEPROM_ADDR), false);
    } else if (command == "state2") {
      applyState(EEPROM.read(EEPROM_ADDR_2), false);
    } else if (command.startsWith("save1 ") && parseBits(command.substring(6), value)) {
      ledState = value;
      EEPROM.write(EEPROM_ADDR, ledState);
      updateLeds();
    } else if (command.startsWith("save2 ") && parseBits(command.substring(6), value)) {
      ledState = value;
      EEPROM.write(EEPROM_ADDR_2, ledState);
      updateLeds();
    }
  }
}
