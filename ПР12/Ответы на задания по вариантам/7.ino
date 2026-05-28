#include <Arduino_FreeRTOS.h>
#include <semphr.h>

SemaphoreHandle_t xSerialSemaphore;

void safePrint(const char *text) {
  if (xSemaphoreTake(xSerialSemaphore, portMAX_DELAY) == pdTRUE) {
    Serial.println(text);
    xSemaphoreGive(xSerialSemaphore);
  }
}

void vTask1(void *pvParameters) { for (;;) { safePrint("Task 1 uses Serial"); vTaskDelay(pdMS_TO_TICKS(500)); } }
void vTask2(void *pvParameters) { for (;;) { safePrint("Task 2 uses Serial"); vTaskDelay(pdMS_TO_TICKS(700)); } }
void vTaskLed(void *pvParameters) { pinMode(LED_BUILTIN, OUTPUT); for (;;) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); vTaskDelay(pdMS_TO_TICKS(300)); } }

void setup() {
  Serial.begin(9600);
  xSerialSemaphore = xSemaphoreCreateBinary();
  xSemaphoreGive(xSerialSemaphore);
  xTaskCreate(vTask1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(vTask2, "Task2", 128, NULL, 1, NULL);
  xTaskCreate(vTaskLed, "LED", 128, NULL, 1, NULL);
}

void loop() {
}
