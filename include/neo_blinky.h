#include "Arduino.h"
#ifndef NEO_BLINKY_H
#define NEO_BLINKY_H
#include <Adafruit_NeoPixel.h>

#define NEO_PIN 45
#define LED_COUNT 1

void TaskNEOBlinky(void *pvParameters);

#endif // NEO_BLINKY_H