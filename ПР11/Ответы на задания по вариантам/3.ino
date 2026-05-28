#include <Arduino_FreeRTOS.h>

void vTaskLed(void *pvParameters) { for (;;) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); vTaskDelay(pdMS_TO_TICKS(300)); } }
void vTaskHello(void *pvParameters) { for (;;) { Serial.println("Hello"); vTaskDelay(pdMS_TO_TICKS(500)); } }
void vTaskWorld(void *pvParameters) { for (;;) { Serial.println("World"); vTaskDelay(pdMS_TO_TICKS(500)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
  xTaskCreate(vTaskHello, "Hello", 128, NULL, 1, NULL);
  xTaskCreate(vTaskWorld, "World", 128, NULL, 1, NULL);
}

void loop() {
}
