#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xMutex;

void printLongMessage(const char *name) {
  if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
    for (int i = 1; i <= 10; i++) {
      Serial.print(name);
      Serial.print(" line ");
      Serial.println(i);
    }
    xSemaphoreGive(xMutex);
  }
}

void vTask1(void *pvParameters) { for (;;) { printLongMessage("Task 1"); vTaskDelay(pdMS_TO_TICKS(1000)); } }
void vTask2(void *pvParameters) { for (;;) { printLongMessage("Task 2"); vTaskDelay(pdMS_TO_TICKS(1000)); } }

void setup() {
  Serial.begin(9600);
  xMutex = xSemaphoreCreateMutex();
  xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(vTask2, "Task2", 128, NULL, 1, NULL);
}

void loop() {
}
