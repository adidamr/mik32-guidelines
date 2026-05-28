#include <Arduino_FreeRTOS.h>

void vTaskCounter(void *pvParameters) { unsigned long counter = 0; for (;;) { Serial.println(counter++); vTaskDelay(pdMS_TO_TICKS(2000)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskCounter, "Counter", 128, NULL, 1, NULL);
}

void loop() {
}
