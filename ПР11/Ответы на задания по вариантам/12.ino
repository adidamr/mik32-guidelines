#include <Arduino_FreeRTOS.h>

void vTaskLed(void *pvParameters) { const int delays[] = {200, 400, 600, 800, 1000}; int i = 0; for (;;) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); vTaskDelay(pdMS_TO_TICKS(delays[i])); i = (i + 1) % 5; } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
}

void loop() {
}
