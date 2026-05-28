#include <Arduino_FreeRTOS.h>

void vTask1(void *pvParameters) {
  for (;;) {
    Serial.println("Task 1");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}
void vTask2(void *pvParameters) {
  for (;;) {
    Serial.println("Task 2");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(9600);
  xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(vTask2, "Task2", 128, NULL, 1, NULL);
}

void loop() {
}
