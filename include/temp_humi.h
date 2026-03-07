#include "Arduino.h"
#ifndef TEMP_HUMI_H
#define TEMP_HUMI_H
#include "DHT20.h"
#include "LiquidCrystal_I2C.h"
#include "global.h"

void temp_humid_task(void *pvParameters);

#endif // TEMP_HUMI_H