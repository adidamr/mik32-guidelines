#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xSerialSemaphore;

void printNumbers(const char *name) {
  if (xSemaphoreTake(xSerialSemaphore, portMAX_DELAY) == pdTRUE) {
    Serial.println(name);
    for (int i = 0; i < 10; i++) {
      Serial.println(i);
    }
    xSemaphoreGive(xSerialSemaphore);
  }
}

void vTask1(void *pvParameters) { for (;;) { printNumbers("Task 1"); vTaskDelay(pdMS_TO_TICKS(500)); } }
void vTask2(void *pvParameters) { for (;;) { printNumbers("Task 2"); vTaskDelay(pdMS_TO_TICKS(500)); } }

void setup() {
  Serial.begin(9600);
  xSerialSemaphore = xSemaphoreCreateBinary();
  xSemaphoreGive(xSerialSemaphore);
  xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(vTask2, "Task2", 128, NULL, 1, NULL);
}

void loop() {
}
