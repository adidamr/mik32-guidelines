#include <Arduino_FreeRTOS.h>

void vTaskHigh(void *pvParameters) { for (;;) { Serial.println("Priority 2 task"); vTaskDelay(pdMS_TO_TICKS(500)); } }
void vTaskLow(void *pvParameters) { for (;;) { Serial.println("Priority 1 task"); vTaskDelay(pdMS_TO_TICKS(500)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskHigh, "High", 128, NULL, 2, NULL);
  xTaskCreate(vTaskLow, "Low", 128, NULL, 1, NULL);
}

void loop() {
}
