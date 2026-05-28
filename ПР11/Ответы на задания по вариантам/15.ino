#include <Arduino_FreeRTOS.h>

void vTaskLed(void *pvParameters) { for (;;) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); vTaskDelay(pdMS_TO_TICKS(100)); } }
void vTaskPrint(void *pvParameters) { for (;;) { Serial.println("Slow message"); vTaskDelay(pdMS_TO_TICKS(2000)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
  xTaskCreate(vTaskPrint, "Print", 128, NULL, 1, NULL);
}

void loop() {
}
