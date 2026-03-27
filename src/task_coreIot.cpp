// #include "task_coreIot.h"

// const char *mqtt_server = "192.168.1.22";
// const int mqtt_port = 1883;
// const char *mqtt_token = "b029a169ba2a...";

// WiFiClient espClient;  
// PubSubClient client(espClient);

// void reconnect() {
//  while (!client.connected()) {
//     Serial.print("Attempting MQTT connection...");
//     // Tạo Client ID ngẫu nhiên để tránh trùng lặp
//     String clientId = "ESP32S3-" + String(random(0xffff), HEX);

//     // Kết nối với Username là Token
//     if (client.connect(clientId.c_str(), mqtt_token, NULL)) {
//         Serial.println("connected to CoreIoT!");
//         // Đăng ký topic để nhận lệnh điều khiển (RPC)
//         client.subscribe("v1/devices/me/rpc/request/+");
//     } else {
//         Serial.print("failed, rc=");
//         Serial.print(client.state());
//         Serial.println(" try again in 5 seconds");
//         vTaskDelay(5000 / portTICK_PERIOD_MS);
//     }
//     }
// }

// void callback(char* topic, byte* payload, unsigned int length) {
//     char message[length + 1];
//     memcpy(message, payload, length);
//     message[length] = '\0'; 
//     Serial.print("Message arrived [");
//     Serial.print(topic);
//     Serial.print("]: ");
//     Serial.println(message);

//     StaticJsonDocument<256> doc;
//     DeserializationError error = deserializeJson(doc, message);
//     if (error) {
//         Serial.print("deserializeJson() failed: ");
//         Serial.println(error.c_str());
//         return;
//     }
//     const char* method = doc["method"];
//     if(method && strcmp(method, "setValue") == 0) {
//         bool state = doc["params"];
//         if(state) {
//             Serial.println("Turning ON the device");
//             digitalWrite(LED_GPIO, HIGH);
//         } else {
//             Serial.println("Turning OFF the device");
//             digitalWrite(LED_GPIO, LOW);
//         }
//     }
// }

// void TaskCoreIOT(void *pvParameters) {
//     pinMode(LED_GPIO, OUTPUT);
//     xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY);

//     client.setServer(mqtt_server, mqtt_port);
//     client.setCallback(callback);

//     while(1){
//         if(!client.connected()) {
//         reconnect();
//         }
//         client.loop();

//         StaticJsonDocument<256> doc;
//         doc["temperature"] = glob_temperature;
//         doc["humidity"]    = glob_humidity;
//         doc["light"]       = glob_light;
//         doc["long"]        = 106.657891; // Tọa độ từ bản Python
//         doc["lat"]         = 10.772175;

//         char buffer[256];
//         serializeJson(doc, buffer);

//         // Gửi dữ liệu lên Topic mặc định
//         if (client.publish("smarthome/device/1/sensor/1", buffer)) {
//             Serial.println("Published: " + String(buffer));
//         } else {
//             Serial.println("Publish failed!");
//         }

//         vTaskDelay(1000); 
//     }
// }

// task_coreIot.cpp






#include "task_coreIot.h"

// 1. Cập nhật IP máy tính đang chạy Django
const char *mqtt_server = "10.28.129.37"; 
const int mqtt_port = 1883;

WiFiClient espClient;  
PubSubClient client(espClient);
Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
int glob_brightness = 0;

void reconnect() {
    while (!client.connected()) {
        Serial.print("Attempting MQTT connection...");
        String clientId = "ESP32S3-HungMinh-" + String(random(0xffff), HEX);

        // Theo hướng dẫn, dùng Token để xác thực nếu cần
        if (client.connect(clientId.c_str(), CORE_IOT_TOKEN.c_str(), NULL)) {
            Serial.println("Connected to Smart Home Broker!");
            // Đăng ký topic nhận lệnh (Ví dụ: device_id = 1)
            client.subscribe("smarthome/device/1/control"); 
        } else {
            Serial.print("failed, rc=");
            Serial.print(client.state());
            vTaskDelay(5000 / portTICK_PERIOD_MS);
        }
    }
}

// Hàm bổ trợ để gửi dữ liệu đúng định dạng JSON {"value": X, "unit": "Y"}
void publishSensor(int deviceId, int sensorId, float value, const char* unit) {
    char topic[64];
    snprintf(topic, sizeof(topic), "smarthome/device/%d/sensor/%d", deviceId, sensorId);

    StaticJsonDocument<64> doc;
    doc["value"] = value;
    doc["unit"]  = unit;

    char buffer[64];
    serializeJson(doc, buffer);
    client.publish(topic, buffer);
    Serial.printf("Published to %s: %s\n", topic, buffer);
}

void callback(char *topic, byte *payload, unsigned int length){
    Serial.print("Message arrived [");
    Serial.print(topic);
    Serial.print("]: ");

    if(strcmp(topic, "smarthome/device/1/control") == 0){
        String message = "";
        for(unsigned int i=0; i<length; i++){
            message += char(payload[i]);
        }

        int brigthess = message.toInt();
        glob_brightness = brigthess; // Cập nhật giá trị brightness toàn cục
        strip.begin();
        // Set all pixels off
        strip.clear();
        strip.show();

        strip.setPixelColor(0, strip.Color(brigthess, 0, brigthess));
        strip.show();
    } 
}

void TaskCoreIOT(void *pvParameters) {
    pinMode(LED_GPIO, OUTPUT);
    // Đợi WiFi sẵn sàng
    xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY);

    client.setServer(mqtt_server, mqtt_port);
    client.setCallback(callback);

    while(1){
        if(!client.connected()) {
            reconnect();
        }
        client.loop();

        publishSensor(1, 1, glob_temperature, "°C");
        publishSensor(2, 2, glob_humidity, "%");
        publishSensor(3, 3, glob_light, "lux");

      
        vTaskDelay(2000 / portTICK_PERIOD_MS); 
    }
}