#include <Arduino_FreeRTOS.h>

void vTaskLed(void *pvParameters) { for (;;) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); vTaskDelay(pdMS_TO_TICKS(250)); } }
void vTaskSeconds(void *pvParameters) { for (;;) { Serial.println(millis() / 1000); vTaskDelay(pdMS_TO_TICKS(1000)); } }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
  xTaskCreate(vTaskSeconds, "Seconds", 128, NULL, 1, NULL);
}

void loop() {
}
