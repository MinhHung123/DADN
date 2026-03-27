#include "Light_sensor.h"

void taskLightSensor(void *pvParameters) {
    pinMode(A0, INPUT);

    while(1){
        int LightValue = analogRead(A0);
        glob_light = map(LightValue, 0, 4095, 0, 100);
        Serial.print("Light Value: ");
        Serial.println(glob_light);
        vTaskDelay(5000);
    }
}