#include <Arduino_FreeRTOS.h>

void vTaskLed(void *pvParameters) {
  pinMode(LED_BUILTIN, OUTPUT);
  for (;;) {
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void vTaskPrint(void *pvParameters) {
  for (;;) {
    Serial.println("Hello from Task 2");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(9600);
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
  xTaskCreate(vTaskPrint, "Print", 128, NULL, 1, NULL);
}

void loop() {
}
