#define LED_PIN 48
#define SDA_PIN GPIO_NUM_11
#define SCL_PIN GPIO_NUM_12

#include <WiFi.h>
#include <Arduino_MQTT_Client.h>
#include <ThingsBoard.h>
#include "DHT20.h"
#include "Wire.h"
#include <ArduinoOTA.h>
#include "led_blinky.h"
#include "neo_blinky.h"
#include "temp_humi.h"

void setup() {
  Serial.begin(115200);
  
  xTaskCreate(TaskLEDControl, "TaskLEDBlinky", 2048, NULL, 2, NULL);
  xTaskCreate(TaskNEOBlinky, "TaskNEOBlinky", 2048, NULL, 2, NULL);
  xTaskCreate(temp_humid_task, "TempHumidTask", 4096, NULL, 2, NULL);
}

void loop() {
  // Serial.println("Hello Custom Board");
  // delay(1000);
}
