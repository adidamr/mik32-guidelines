#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xLock;

void vLow(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(xLock, portMAX_DELAY) == pdTRUE) {
      Serial.println("Low priority owns lock");
      vTaskDelay(pdMS_TO_TICKS(1000));
      xSemaphoreGive(xLock);
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void vMedium(void *pvParameters) { for (;;) { Serial.println("Medium priority work"); vTaskDelay(pdMS_TO_TICKS(200)); } }
void vHigh(void *pvParameters) { for (;;) { if (xSemaphoreTake(xLock, portMAX_DELAY) == pdTRUE) { Serial.println("High priority got lock"); xSemaphoreGive(xLock); } vTaskDelay(pdMS_TO_TICKS(500)); } }

void setup() {
  Serial.begin(9600);
  xLock = xSemaphoreCreateBinary();
  xSemaphoreGive(xLock);
  xTaskCreate(vLow, "Low", 128, NULL, 1, NULL);
  xTaskCreate(vMedium, "Medium", 128, NULL, 2, NULL);
  xTaskCreate(vHigh, "High", 128, NULL, 3, NULL);
}

void loop() {
}
