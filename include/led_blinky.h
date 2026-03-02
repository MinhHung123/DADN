#include <Arduino.h>
#ifndef LED_BLINKY_H
#define LED_BLINKY_H

#define LED_GPIO 48

void TaskLEDControl(void *pvParameters);

#endif // LED_BLINKY_H