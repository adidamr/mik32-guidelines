#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xLock;

void vTask1(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(xLock, portMAX_DELAY) == pdTRUE) {
      Serial.println("Task 1 line 1");
      Serial.println("Task 1 line 2");
      Serial.println("Task 1 line 3");
      xSemaphoreGive(xLock);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}
void vTask2(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(xLock, portMAX_DELAY) == pdTRUE) {
      Serial.println("Task 2 line 1");
      Serial.println("Task 2 line 2");
      Serial.println("Task 2 line 3");
      xSemaphoreGive(xLock);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(9600);
  xLock = xSemaphoreCreateBinary();
  xSemaphoreGive(xLock);
  xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(vTask2, "Task2", 128, NULL, 1, NULL);
}

void loop() {
}
