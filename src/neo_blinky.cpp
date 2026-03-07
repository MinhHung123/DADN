#include "neo_blinky.h"

void TaskNEOBlinky(void *pvParameters) {
  Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
  strip.begin();
  // Set all pixels off
  strip.clear();
  strip.show();

  while(1){
    // Set the first pixel to red
    strip.setPixelColor(0, strip.Color(0, 0, 5));
    strip.show();
    vTaskDelay(1000);

    // Set the first pixel to green
    strip.setPixelColor(0, strip.Color(0, 5, 0));
    strip.show();
    vTaskDelay(1000);

    // Set the first pixel to blue
    strip.setPixelColor(0, strip.Color(0, 0, 5));
    strip.show();
    vTaskDelay(1000);
  }
}