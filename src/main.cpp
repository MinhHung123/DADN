#define LED_GPIO 48
#define SDA_PIN GPIO_NUM_11
#define SCL_PIN GPIO_NUM_12

#include <WiFi.h>
#include <Arduino_MQTT_Client.h>
#include <ThingsBoard.h>
#include "global.h"
#include <LittleFS.h>
#include <Arduino.h>
#include "DHT20.h"
#include "Wire.h"
#include <ArduinoOTA.h>
#include "led_blinky.h"
#include "neo_blinky.h"
#include "temp_humi.h"
#include "mainServer.h"
#include "task_coreIot.h"
#include "Light_sensor.h"
#include "button.h"

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  pinMode(BUTTON_PIN_1, INPUT_PULLUP);
  pinMode(BUTTON_PIN_2, INPUT_PULLUP);
  setupSTAMode();

  //xTaskCreate(TaskLEDControl, "TaskLEDBlinky", 2048, NULL, 2, NULL);
  //xTaskCreate(TaskNEOBlinky, "TaskNEOBlinky", 2048, NULL, 2, NULL);
  xTaskCreate(temp_humid_task, "TempHumidTask", 4096, NULL, 2, NULL);
  xTaskCreate(taskLightSensor, "TaskLightSensor", 2048, NULL, 2, NULL);
  xTaskCreate(TaskCoreIOT, "TaskCoreIOT", 4096, NULL, 2, NULL);
  
}

void loop() {
  //
  scanButton();
}
