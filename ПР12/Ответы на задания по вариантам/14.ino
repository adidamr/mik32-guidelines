#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xLock;

void vTask1(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(xLock, portMAX_DELAY) == pdTRUE) {
      Serial.println("Fast task ");
      xSemaphoreGive(xLock);
    }
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}
void vTask2(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(xLock, portMAX_DELAY) == pdTRUE) {
      Serial.println("Slow task ");
      xSemaphoreGive(xLock);
    }
    vTaskDelay(pdMS_TO_TICKS(800));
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
