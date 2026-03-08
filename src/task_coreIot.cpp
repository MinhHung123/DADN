#include "task_coreIot.h"

const char *mqtt_server = "app.coreiot.io";
const int mqtt_port = 1883;
const char *mqtt_token = "mo9o7szgoqavde8xo7h9";

WiFiClient espClient;  
PubSubClient client(espClient);

void reconnect() {
 while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Tạo Client ID ngẫu nhiên để tránh trùng lặp
    String clientId = "ESP32S3-" + String(random(0xffff), HEX);

    // Kết nối với Username là Token
    if (client.connect(clientId.c_str(), mqtt_token, NULL)) {
        Serial.println("connected to CoreIoT!");
        // Đăng ký topic để nhận lệnh điều khiển (RPC)
        client.subscribe("v1/devices/me/rpc/request/+");
    } else {
        Serial.print("failed, rc=");
        Serial.print(client.state());
        Serial.println(" try again in 5 seconds");
        vTaskDelay(5000 / portTICK_PERIOD_MS);
    }
    }
}

void callback(char* topic, byte* payload, unsigned int length) {
    char message[length + 1];
    memcpy(message, payload, length);
    message[length] = '\0'; 
    Serial.print("Message arrived [");
    Serial.print(topic);
    Serial.print("]: ");
    Serial.println(message);

    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, message);
    if (error) {
        Serial.print("deserializeJson() failed: ");
        Serial.println(error.c_str());
        return;
    }
    const char* method = doc["method"];
    if(method && strcmp(method, "setValue") == 0) {
        bool state = doc["params"];
        if(state) {
            Serial.println("Turning ON the device");
            digitalWrite(LED_GPIO, HIGH);
        } else {
            Serial.println("Turning OFF the device");
            digitalWrite(LED_GPIO, LOW);
        }
    }
}

void TaskCoreIOT(void *pvParameters) {
    xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY);

    client.setServer(mqtt_server, mqtt_port);
    client.setCallback(callback);

    while(1){
        if(!client.connected()) {
        reconnect();
        }
        client.loop();

        StaticJsonDocument<256> doc;
        doc["temperature"] = glob_temperature;
        doc["humidity"]    = glob_humidity;
        doc["long"]        = 106.657891; // Tọa độ từ bản Python
        doc["lat"]         = 10.772175;

        char buffer[256];
        serializeJson(doc, buffer);

        // Gửi dữ liệu lên Topic mặc định
        if (client.publish("v1/devices/me/telemetry", buffer)) {
            Serial.println("Published: " + String(buffer));
        } else {
            Serial.println("Publish failed!");
        }

        vTaskDelay(1000); 
    }
}