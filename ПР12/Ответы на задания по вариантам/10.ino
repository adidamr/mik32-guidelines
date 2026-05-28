#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xEventSemaphore;

void vTaskWaiter1(void *pvParameters) { for (;;) { if (xSemaphoreTake(xEventSemaphore, portMAX_DELAY) == pdTRUE) Serial.println("Task 1 event"); } }
void vTaskWaiter2(void *pvParameters) { for (;;) { if (xSemaphoreTake(xEventSemaphore, portMAX_DELAY) == pdTRUE) Serial.println("Task 2 event"); } }
void vTaskEvent(void *pvParameters) { for (;;) { xSemaphoreGive(xEventSemaphore); vTaskDelay(pdMS_TO_TICKS(2000)); } }

void setup() {
  Serial.begin(9600);
  xEventSemaphore = xSemaphoreCreateBinary();
  xTaskCreate(vTaskWaiter1, "Wait1", 128, NULL, 1, NULL);
  xTaskCreate(vTaskWaiter2, "Wait2", 128, NULL, 1, NULL);
  xTaskCreate(vTaskEvent, "Event", 128, NULL, 1, NULL);
}

void loop() {
}
