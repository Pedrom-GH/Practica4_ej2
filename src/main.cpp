#include <Arduino.h>

// Definimos el LED (el pin 2 suele ser el azul integrado)
const int ledPin = 2; 

// 1. Declaramos el semáforo para sincronizar [cite: 198]
SemaphoreHandle_t xSemaforoSincro;

// Tarea que se encarga exclusivamente de ENCENDER
void tareaEnciende(void *pvParameters) {
  for(;;) {
    // Esperamos a que el semáforo esté libre para actuar
    if(xSemaphoreTake(xSemaforoSincro, portMAX_DELAY) == pdTRUE) {
      digitalWrite(ledPin, HIGH);
      Serial.println("Tarea 1: He ENCENDIDO el LED");
      
      vTaskDelay(pdMS_TO_TICKS(1000)); // Espera un segundo encendido
      
      // 2. "SOLTAMOS" el semáforo para que la Tarea 2 pueda ejecutarse [cite: 198]
      xSemaphoreGive(xSemaforoSincro);
      
      // Pausa técnica para no volver a tomar el semáforo antes que la otra tarea
      vTaskDelay(pdMS_TO_TICKS(10)); 
    }
  }
}

// Tarea que se encarga exclusivamente de APAGAR
void tareaApaga(void *pvParameters) {
  for(;;) {
    // Esperamos a que la Tarea 1 nos de el pase
    if(xSemaphoreTake(xSemaforoSincro, portMAX_DELAY) == pdTRUE) {
      digitalWrite(ledPin, LOW);
      Serial.println("Tarea 2: He APAGADO el LED");
      
      vTaskDelay(pdMS_TO_TICKS(1000)); // Espera un segundo apagado
      
      // Devolvemos el turno a la Tarea 1
      xSemaphoreGive(xSemaforoSincro);
      
      vTaskDelay(pdMS_TO_TICKS(10));
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  // 3. Creamos el semáforo binario antes de lanzar las tareas [cite: 198]
  xSemaforoSincro = xSemaphoreCreateBinary();
  
  // Damos el primer "token" para que la primera tarea arranque
  xSemaphoreGive(xSemaforoSincro);

  // Creamos las dos tareas sincronizadas
  xTaskCreate(tareaEnciende, "Enciende", 2048, NULL, 1, NULL);
  xTaskCreate(tareaApaga, "Apaga", 2048, NULL, 1, NULL);
}

void loop() {
  // Nada por aquí, RTOS tiene el control
}