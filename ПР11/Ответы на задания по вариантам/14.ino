#include <Arduino_FreeRTOS.h>

void vTaskA(void *pvParameters) { for (;;) { Serial.println("Interval 500 ms"); vTaskDelay(pdMS_TO_TICKS(500)); } }
void vTaskB(void *pvParameters) { for (;;) { Serial.println("Interval 1500 ms"); vTaskDelay(pdMS_TO_TICKS(1500)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println("Start");
  xTaskCreate(vTaskA, "A", 128, NULL, 1, NULL);
  xTaskCreate(vTaskB, "B", 128, NULL, 1, NULL);
}

void loop() {
}
