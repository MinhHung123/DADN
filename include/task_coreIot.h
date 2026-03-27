#ifndef TASK_COREIOT_H
#define TASK_COREIOT_H

#include <Arduino.h>
#include <WiFi.h>
#include "global.h"
#include <PubSubClient.h>
#include <ArduinoJSON.h>
#include <Adafruit_NeoPixel.h>

#define NEO_PIN 45
#define LED_COUNT 1

extern int glob_brightness;

void TaskCoreIOT(void *pvParameters);
void callback(char *topic, byte *payload, unsigned int length);

#endif // TASK_COREIOT_H