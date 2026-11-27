#include <WiFiManager.h>          // Für einfache WLAN-Konfiguration
#include <PubSubClient.h>         // Für MQTT
#include <WiFi.h>                 // ESP32 WLAN

// -------------------- Konfiguration --------------------
#define RELAIS_PIN 5              // GPIO-Pin für Relais (anpassen!)
const char* mqtt_server = "192.168.1.100"; // IP deines Raspberry Pi (MQTT Broker)
const int mqtt_port = 1883;

// -------------------- Globale Objekte -----------------
WiFiClient espClient;
PubSubClient client(espClient);

// -------------------- Funktionen ----------------------
void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) message += (char)payload[i];

  if (String(topic) == "smartrelai/relais1") {
    if (message == "ON") digitalWrite(RELAIS_PIN, HIGH);
    else if (message == "OFF") digitalWrite(RELAIS_PIN, LOW);
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Verbinde mit MQTT...");
    if (client.connect("ESP32Client")) {
      Serial.println("verbunden!");
      client.subscribe("smartrelai/relais1"); // Kanal abonnieren
    } else {
      Serial.print("Fehler, rc=");
      Serial.print(client.state());
      Serial.println(" 5 Sekunden warten...");
      delay(5000);
    }
  }
}

// -------------------- Setup ---------------------------
void setup() {
  Serial.begin(115200);
  pinMode(RELAIS_PIN, OUTPUT);

  // WiFiManager starten
  WiFiManager wifiManager;
  wifiManager.autoConnect("SmartRelaisAP"); // AP-Name für Konfiguration
  Serial.println("WLAN verbunden!");

  // MQTT Setup
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

// -------------------- Loop ----------------------------
void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}