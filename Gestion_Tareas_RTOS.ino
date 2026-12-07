
#include <Arduino_FreeRTOS.h>

struct LedConfig
{
    uint8_t pin;
    uint16_t tiempo;
};

static LedConfig verde = {11, 250};
static LedConfig rojo = {12, 500};
static LedConfig amarillo = {10, 1000};

TaskHandle_t hVerde = NULL;
TaskHandle_t hRojo = NULL;
TaskHandle_t hAmarillo = NULL;
TaskHandle_t hControl = NULL;

void vTaskLed(void *pvParameters)
{
    LedConfig *led = (LedConfig *)pvParameters;

    for (;;)
    {
        digitalWrite(led->pin, !digitalRead(led->pin));

        taskENTER_CRITICAL();
        uint16_t tiempo = led->tiempo;
        taskEXIT_CRITICAL();

        vTaskDelay(pdMS_TO_TICKS(tiempo));
    }
}

// Consulta de estado y prioridad

void mostrarEstado(TaskHandle_t tarea)
{
    Serial.print(F("Estado: "));

    switch (eTaskGetState(tarea))
    {
        case eRunning:
            Serial.print(F("Running"));
            break;

        case eReady:
            Serial.print(F("Ready"));
            break;

        case eBlocked:
            Serial.print(F("Blocked"));
            break;

        case eSuspended:
            Serial.print(F("Suspended"));
            break;

        default:
            Serial.print(F("Otro"));
            break;
    }

    Serial.print(F(" | Prioridad: "));
    Serial.println(uxTaskPriorityGet(tarea));
}

// Tarea de control

void vTaskControl(void *pvParameters)
{
    for (;;)
    {
        if (Serial.available() > 0)
        {
            char comando = Serial.read();

            switch (comando)
            {
                case 'a':
                    vTaskSuspend(hRojo);
                    digitalWrite(12, LOW);
                    Serial.println(F("LED rojo suspendido"));
                    break;

                case 'b':
                    vTaskResume(hRojo);
                    Serial.println(F("LED rojo reanudado"));
                    break;

                case 'c':
                    vTaskPrioritySet(hVerde, 2);
                    Serial.println(F("Prioridad verde: 2"));
                    break;

                case 'd':
                    vTaskPrioritySet(hVerde, 1);
                    Serial.println(F("Prioridad verde: 1"));
                    break;

                case 'e':
                    Serial.print(F("Verde - "));
                    mostrarEstado(hVerde);

                    Serial.print(F("Rojo - "));
                    mostrarEstado(hRojo);

                    Serial.print(F("Amarillo - "));
                    mostrarEstado(hAmarillo);

                    Serial.print(F("Control - "));
                    mostrarEstado(hControl);
                    break;

                case 'f':
                    taskENTER_CRITICAL();

                    if (verde.tiempo == 250)
                        verde.tiempo = 750;
                    else
                        verde.tiempo = 250;

                    taskEXIT_CRITICAL();

                    Serial.print(F("Tiempo verde: "));
                    Serial.print(verde.tiempo);
                    Serial.println(F(" ms"));
                    break;

                case 'g':
                    Serial.print(F("Pila verde: "));
                    Serial.println(
                        uxTaskGetStackHighWaterMark(hVerde));

                    Serial.print(F("Pila roja: "));
                    Serial.println(
                        uxTaskGetStackHighWaterMark(hRojo));

                    Serial.print(F("Pila amarilla: "));
                    Serial.println(
                        uxTaskGetStackHighWaterMark(hAmarillo));

                    Serial.print(F("Pila control: "));
                    Serial.println(
                        uxTaskGetStackHighWaterMark(hControl));
                    break;

                case '\n':
                case '\r':
                    break;

                default:
                    Serial.println(F("Comando no valido"));
                    break;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

// Configuracion inicial

void setup()
{
    Serial.begin(9600);

    pinMode(11, OUTPUT);
    pinMode(12, OUTPUT);
    pinMode(10, OUTPUT);

    digitalWrite(11, LOW);
    digitalWrite(12, LOW);
    digitalWrite(10, LOW);

    if (
        xTaskCreate(vTaskLed, "Verde", 128,
                    &verde, 1, &hVerde) != pdPASS ||

        xTaskCreate(vTaskLed, "Rojo", 128,
                    &rojo, 2, &hRojo) != pdPASS ||

        xTaskCreate(vTaskLed, "Amarillo", 128,
                    &amarillo, 1, &hAmarillo) != pdPASS ||

        xTaskCreate(vTaskControl, "Control", 256,
                    NULL, 3, &hControl) != pdPASS
    )
    {
        Serial.println(F("Error al crear las tareas"));
        while (1);
    }

    Serial.println(F("Sistema FreeRTOS iniciado"));
    Serial.println(F("a: Suspender LED rojo"));
    Serial.println(F("b: Reanudar LED rojo"));
    Serial.println(F("c: Aumentar prioridad"));
    Serial.println(F("d: Restablecer prioridad"));
    Serial.println(F("e: Consultar estados"));
    Serial.println(F("f: Cambiar parpadeo"));
    Serial.println(F("g: Consultar pila"));
}

void loop()
{
}
