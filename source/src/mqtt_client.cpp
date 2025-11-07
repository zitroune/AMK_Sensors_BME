#include "mqtt_client.h"
#include "secrets.h"

#include <WiFi.h>
#include <PubSubClient.h>

#define LONG_PRESS_PAYLOAD "CALIBRATION"
#define SHORT_PRESS_PAYLOAD "START"


WiFiClient espClient;
PubSubClient mqttClient(espClient);

static bool mqttConnected = false;
static unsigned long lastReconnectAttempt = 0;


bool initMQTT() {
    Serial.println("Connect to Wifi...");
    WiFi.begin(ssid, password);
    int retry = 0;
    while (WiFi.status() != WL_CONNECTED && retry++ < 20) {
        delay(500);
        Serial.print(".");
    }
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\n[MQTT] Wifi connection failed!");
        return false;
    }
    Serial.println("\n[MQTT] connected with Wifi.");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());

    mqttClient.setServer(mqtt_server, mqtt_port);
    mqttClient.setKeepAlive(60);
    mqttClient.setSocketTimeout(5);
    Serial.println("[MQTT] Connect with Broker...");

    if (mqttClient.connect("ESP32S2Logger")) {
        mqttConnected = true;
        Serial.println("[MQTT] Connected with Broker!");
    } else {
        Serial.print("[MQTT] Broker connection failed, rc=");
        Serial.println(mqttClient.state());
    }
    return mqttConnected;
}

// --- 
String startLog() {
    if (!mqttConnected) return "";
    Serial.println("[MQTT] Start Logging Session...");
    mqttClient.publish("bme", SHORT_PRESS_PAYLOAD);
    return "mqtt_session";
}

String stopLog() {
    if (!mqttConnected) return "";
    Serial.println("[MQTT] Start Logging Session...");
    mqttClient.publish("bme", LONG_PRESS_PAYLOAD);
    return "mqtt_session";
}


// --- 
void logToMQTT(float t, float h, float p, float r) {
    if (!mqttConnected) return;

    char payload[128];
    snprintf(payload, sizeof(payload),"%.2f,%.2f,%.2f, %.2f",t, h, p, r);

    mqttClient.publish("bme", payload);
}

static void reconnectMQTT() {
    if (!mqttConnected && WiFi.status() == WL_CONNECTED) {
        Serial.println("[MQTT] Reconnecting...");
        if (mqttClient.connect("ESP32S2Logger")) {
            mqttConnected = true;
            Serial.println("[MQTT] Reconnected to Broker!");
        }
    }
}

// --- Loop for MQTT ---
void mqttLoop() {
    if (WiFi.status() != WL_CONNECTED) {
        mqttConnected = false;
        return;
    }

    // If MQTT disconnect → try to reconnect every 5 s
    if (!mqttClient.connected()) {
        mqttConnected = false;
        unsigned long now = millis();
        if (now - lastReconnectAttempt > 5000) {
            lastReconnectAttempt = now;
            Serial.println("[MQTT] Connection lost — trying to reconnect...");
            if (mqttClient.connect("ESP32S2Logger")) {
                mqttConnected = true;
                Serial.println("[MQTT] Reconnected to broker!");
            }
        }
        return;
    }

    // MQTT keep active
    mqttClient.loop();
}