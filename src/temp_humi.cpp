#include "temp_humi.h"
DHT20 dht20;
LiquidCrystal_I2C lcd(33, 16, 2);

void temp_humid_task(void *pvParameters){
    dht20.begin();
    while(1){

        dht20.read();
        float temperature = dht20.getTemperature();
        float humidity = dht20.getHumidity();

        if(isnan(temperature) || isnan(humidity)){
            Serial.println("Failed to read from DHT20 sensor!");
            temperature = humidity = -1;
        } 

        glob_humidity = humidity;
        glob_temperature = temperature;

        Serial.print("Temperature: ");
        Serial.print(temperature);  
        Serial.print(" °C, Humidity: ");
        Serial.print(humidity);
        Serial.println(" %");
        vTaskDelay(5000);
    }
}