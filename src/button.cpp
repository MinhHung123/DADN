#include "button.h"
#include <Adafruit_NeoPixel.h> 
#include <PubSubClient.h>
extern Adafruit_NeoPixel strip; 
extern PubSubClient client;
int last_state_1 = HIGH; // Biến lưu trạng thái trước đó của nút nhấn
int last_state_2 = HIGH; // Biến lưu trạng thái trước đó của nút nhấn

// void scanButton(){
//     if(digitalRead(BUTTON_PIN_1) == LOW){
//         delay(50);
//         Serial.println("Button Pressed!");
//         glob_brightness -= 20;
//         if(glob_brightness < 0) glob_brightness = 0;
//         Serial.print("Brightness: ");
//         Serial.println(glob_brightness);
//         strip.begin();
//         // Set all pixels off
//         strip.clear();
//         strip.show();
//         strip.setPixelColor(0, strip.Color(glob_brightness, 0, glob_brightness));
//         strip.show();
//         if(digitalRead(BUTTON_PIN_1) == LOW){
//             while(digitalRead(BUTTON_PIN_1) == LOW);
//         }
//     }
//     if(digitalRead(BUTTON_PIN_2) == LOW){
//         delay(50);
//         Serial.println("Button Pressed!");
//         glob_brightness += 20;
//         if(glob_brightness > 255) glob_brightness = 255;
//         Serial.print("Brightness: ");
//         Serial.println(glob_brightness);
//         strip.begin();
//         // Set all pixels off
//         strip.clear();
//         strip.show();
//         strip.setPixelColor(0, strip.Color(glob_brightness, 0, glob_brightness));
//         strip.show();
//         if(digitalRead(BUTTON_PIN_2) == LOW){
//             while(digitalRead(BUTTON_PIN_2) == LOW);
//         }
//     }
// }

void scanButton(){
    int current_state_1 = digitalRead(BUTTON_PIN_1);
    int current_state_2 = digitalRead(BUTTON_PIN_2);

    if(current_state_1 == LOW && last_state_1 == HIGH){
        delay(50);
        Serial.println("Button 1 Pressed!");
        glob_brightness = max(0, glob_brightness - 20);
        Serial.print("Brightness: ");
        Serial.println(glob_brightness);
        updateAndPulish();
        if(digitalRead(BUTTON_PIN_1) == LOW){
            while(digitalRead(BUTTON_PIN_1) == LOW);
        }
    }
    last_state_1 = current_state_1;

    if(current_state_2 == LOW && last_state_2 == HIGH){
        delay(50);
        Serial.println("Button 2 Pressed!");
        glob_brightness = min(255, glob_brightness + 20);
        Serial.print("Brightness: ");
        Serial.println(glob_brightness);
        updateAndPulish();
        if(digitalRead(BUTTON_PIN_2) == LOW){
            while(digitalRead(BUTTON_PIN_2) == LOW);
        }
    }
    last_state_2 = current_state_2;

}

void updateAndPulish(){
    strip.setPixelColor(0, strip.Color(glob_brightness, 0, glob_brightness));
    strip.show();
    // Gửi dữ liệu brightness mới lên MQTT
    String topic = "smarthome/device/5/status";
    String payload = "{\"brightness\": " + String(glob_brightness) + "}";
    if(client.publish(topic.c_str(), payload.c_str())) {
        Serial.println("Published: " + topic + " " + payload);
    }
}

// void updateAndPulish(){
//     strip.setPixelColor(0, strip.Color(glob_brightness, 0, glob_brightness));
//     strip.show();
//     String topic = "smarthome/device/5/status";
//     bool is_on = (glob_brightness > 0);
//     String payload = "{\"status\": " + String(is_on ? "true" : "false") + "}";
//     if(client.publish(topic.c_str(), payload.c_str())) {
//         Serial.println("Published Status: " + topic + " " + payload);
//     }
// }