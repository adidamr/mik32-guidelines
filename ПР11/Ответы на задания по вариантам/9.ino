#include <Arduino_FreeRTOS.h>

void vTaskLed(void *pvParameters) { for (;;) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); vTaskDelay(pdMS_TO_TICKS(400)); } }
void vTaskA(void *pvParameters) { for (;;) { Serial.println("A"); vTaskDelay(pdMS_TO_TICKS(600)); } }
void vTaskB(void *pvParameters) { for (;;) { Serial.println("B"); vTaskDelay(pdMS_TO_TICKS(800)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
  xTaskCreate(vTaskA, "A", 128, NULL, 1, NULL);
  xTaskCreate(vTaskB, "B", 128, NULL, 1, NULL);
}

void loop() {
}
