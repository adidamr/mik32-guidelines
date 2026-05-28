#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xCounterSemaphore;
volatile long counter = 0;

void incrementCounter(const char *name) {
  if (xSemaphoreTake(xCounterSemaphore, portMAX_DELAY) == pdTRUE) {
    counter++;
    Serial.print(name);
    Serial.print(": ");
    Serial.println(counter);
    xSemaphoreGive(xCounterSemaphore);
  }
}

void vTask1(void *pvParameters) { for (;;) { incrementCounter("Task 1"); vTaskDelay(pdMS_TO_TICKS(300)); } }
void vTask2(void *pvParameters) { for (;;) { incrementCounter("Task 2"); vTaskDelay(pdMS_TO_TICKS(500)); } }

void setup() {
  Serial.begin(9600);
  xCounterSemaphore = xSemaphoreCreateBinary();
  xSemaphoreGive(xCounterSemaphore);
  xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(vTask2, "Task2", 128, NULL, 1, NULL);
}

void loop() {
}
