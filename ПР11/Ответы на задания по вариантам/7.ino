#include <Arduino_FreeRTOS.h>

void vTaskLed(void *pvParameters) { for (;;) { digitalWrite(LED_BUILTIN, HIGH); vTaskDelay(pdMS_TO_TICKS(100)); digitalWrite(LED_BUILTIN, LOW); vTaskDelay(pdMS_TO_TICKS(100)); } }
void vTaskPrint(void *pvParameters) { for (;;) { Serial.println("Message"); vTaskDelay(pdMS_TO_TICKS(500)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
  xTaskCreate(vTaskPrint, "Print", 128, NULL, 1, NULL);
}

void loop() {
}
