// Program 1: without synchronization.
#include <Arduino_FreeRTOS.h>

void vTask1(void *pvParameters) {
  for (;;) {
    Serial.print("Task 1: Counter = ");
    Serial.println(millis());
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void vTask2(void *pvParameters) {
  for (;;) {
    Serial.print("Task 2: Counter = ");
    Serial.println(millis() * 2);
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

/*
Program 2 from the practical work uses a binary semaphore:

#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xSerialSemaphore;

void vTask1(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(xSerialSemaphore, portMAX_DELAY) == pdTRUE) {
      Serial.print("Task 1: Counter = ");
      Serial.println(millis());
      xSemaphoreGive(xSerialSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void vTask2(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(xSerialSemaphore, portMAX_DELAY) == pdTRUE) {
      Serial.print("Task 2: Counter = ");
      Serial.println(millis() * 2);
      xSemaphoreGive(xSerialSemaphore);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(9600);
  xSerialSemaphore = xSemaphoreCreateBinary();
  xSemaphoreGive(xSerialSemaphore);
  xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(vTask2, "Task2", 128, NULL, 1, NULL);
}

void loop() {
}
*/
