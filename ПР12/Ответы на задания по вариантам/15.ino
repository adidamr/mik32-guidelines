#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xSerialSemaphore;

void vProtected1(void *pvParameters) { for (;;) { if (xSemaphoreTake(xSerialSemaphore, portMAX_DELAY) == pdTRUE) { Serial.println("Protected task 1"); xSemaphoreGive(xSerialSemaphore); } vTaskDelay(pdMS_TO_TICKS(500)); } }
void vProtected2(void *pvParameters) { for (;;) { if (xSemaphoreTake(xSerialSemaphore, portMAX_DELAY) == pdTRUE) { Serial.println("Protected task 2"); xSemaphoreGive(xSerialSemaphore); } vTaskDelay(pdMS_TO_TICKS(700)); } }
void vFreeTask(void *pvParameters) { for (;;) { Serial.println("Independent task"); vTaskDelay(pdMS_TO_TICKS(900)); } }

void setup() {
  Serial.begin(9600);
  xSerialSemaphore = xSemaphoreCreateBinary();
  xSemaphoreGive(xSerialSemaphore);
  xTaskCreate(vProtected1, "P1", 128, NULL, 1, NULL);
  xTaskCreate(vProtected2, "P2", 128, NULL, 1, NULL);
  xTaskCreate(vFreeTask, "Free", 128, NULL, 1, NULL);
}

void loop() {
}
