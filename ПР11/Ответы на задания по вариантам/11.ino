#include <Arduino_FreeRTOS.h>

void vTaskFirst(void *pvParameters) { for (;;) { Serial.println("First task"); vTaskDelay(pdMS_TO_TICKS(500)); } }
void vTaskSecond(void *pvParameters) { vTaskDelay(pdMS_TO_TICKS(250)); for (;;) { Serial.println("Second task"); vTaskDelay(pdMS_TO_TICKS(500)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskFirst, "First", 128, NULL, 1, NULL);
  xTaskCreate(vTaskSecond, "Second", 128, NULL, 1, NULL);
}

void loop() {
}
