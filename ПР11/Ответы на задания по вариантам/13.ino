#include <Arduino_FreeRTOS.h>

volatile unsigned long counter = 0;
void vTaskLed(void *pvParameters) { for (;;) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); vTaskDelay(pdMS_TO_TICKS(1000)); } }
void vTaskCount(void *pvParameters) { for (;;) { counter++; vTaskDelay(pdMS_TO_TICKS(100)); } }
void vTaskPrint(void *pvParameters) { for (;;) { Serial.println(counter); vTaskDelay(pdMS_TO_TICKS(1000)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
  xTaskCreate(vTaskCount, "Count", 128, NULL, 1, NULL);
  xTaskCreate(vTaskPrint, "Print", 128, NULL, 1, NULL);
}

void loop() {
}
