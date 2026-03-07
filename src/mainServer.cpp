#include "mainServer.h"
#include <LittleFS.h>

void setupSTAMode(){
    WiFi.mode(WIFI_STA);
    WiFi.begin(wifi_ssid.c_str(), wifi_password.c_str());
    Serial.println("Connecting to WiFi...");
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) { // Thử kết nối tối đa 20 lần
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if(WiFi.status() == WL_CONNECTED) {
        Serial.println("\nConnected to WiFi!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
        isWifiConnected = true;
        xSemaphoreGive(xBinarySemaphoreInternet); // Phát tín hiệu WiFi đã sẵn sàng
    } else {
        Serial.println("\nFailed to connect to WiFi.");
        isWifiConnected = false;
    }
}