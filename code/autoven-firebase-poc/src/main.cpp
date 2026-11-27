// Autoven - Test ESP32 <-> Firebase mit ECHTEM Sensor (AM2302 / DHT22)
// misst alle 10 s die Temperatur und schickt sie an Firebase, liest Start/Stop von der App

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include "geheim.h"   // WLAN und Firebase-Adresse

#define DHT_PIN  10         // XIAO ESP32-C3: Pin D10 = GPIO10
#define DHT_TYP  DHT22      // AM2302 = DHT22
DHT dht(DHT_PIN, DHT_TYP);

WiFiClientSecure client;
HTTPClient http;

String zustand = "idle";    // idle oder cooking (Start/Stop von der App)
float temperatur = NAN;     // gemessen vom DHT22
float feuchte = NAN;
unsigned long startZeit = 0;

unsigned long letztesSenden = 0;
unsigned long letzterAbruf = 0;
unsigned long letzteMessung = 0;
unsigned long long letzterBefehl = 0;  // issuedAt vom letzten Befehl
bool ersterAbruf = true;
bool startZeitSenden = false;


void wlanVerbinden() {
  Serial.print("Verbinde mit WLAN ");
  WiFi.begin(WLAN_NAME, WLAN_PASSWORT);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.println("WLAN verbunden, IP: " + WiFi.localIP().toString());
}


// schickt eine Anfrage an Firebase (GET, PATCH oder POST) und gibt die Antwort zurueck
String firebase(String methode, String pfad, String daten) {
  String url = "https://" + String(FIREBASE_HOST) + "/" + pfad + ".json";

  http.begin(client, url);
  unsigned long t = millis();
  int code = http.sendRequest(methode.c_str(), daten);
  t = millis() - t;

  String antwort = "";
  if (code == 200) {
    antwort = http.getString();
  }
  http.end();

  if (code == 200) {
    Serial.printf("  %-4s %-21s OK  %lu ms\n", methode.c_str(), pfad.c_str(), t);
  } else {
    Serial.printf("  %-4s %-21s FEHLER %d\n", methode.c_str(), pfad.c_str(), code);
  }
  return antwort;
}


// liest den DHT22; gibt false zurueck, wenn der Sensor nichts liefert
bool messen() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    Serial.println("!!! SENSORFEHLER: DHT22 liefert keinen Wert (Verkabelung/Pull-up pruefen)");
    return false;
  }
  temperatur = t;
  feuchte = h;
  return true;
}


void liveSenden() {
  int laufzeit = 0;
  if (zustand != "idle") laufzeit = (millis() - startZeit) / 1000;

  // Es gibt nur EINEN Sensor: die gemessene Temperatur geht in coreTemp UND ovenTemp,
  // damit die App beide Felder hat. Die Luftfeuchte kommt als eigenes Feld dazu.
  String daten = "{";
  daten += "\"coreTemp\":" + String(temperatur, 1) + ",";
  daten += "\"ovenTemp\":" + String(temperatur, 1) + ",";
  daten += "\"humidity\":" + String(feuchte, 1) + ",";
  daten += "\"source\":\"dht22\",";
  daten += "\"targetCoreTemp\":72,";
  daten += "\"runningSec\":" + String(laufzeit) + ",";
  daten += "\"state\":\"" + zustand + "\",";

  if (startZeitSenden) {
    daten += "\"startedAt\":{\".sv\":\"timestamp\"},";
    startZeitSenden = false;
  }
  if (zustand == "idle") daten += "\"startedAt\":null,";

  daten += "\"updatedAt\":{\".sv\":\"timestamp\"}";
  daten += "}";

  firebase("PATCH", "autoven/live", daten);
  Serial.println("       " + daten);
}


// haengt einen Messwert mit Zeitstempel an autoven/notifications an
void notificationSenden(String type, String text) {
  String daten = "{";
  daten += "\"time\":{\".sv\":\"timestamp\"},";
  daten += "\"type\":\"" + type + "\",";
  daten += "\"text\":\"" + text + "\",";
  daten += "\"coreTemp\":" + String(temperatur, 1) + ",";
  daten += "\"ovenTemp\":" + String(temperatur, 1) + ",";
  daten += "\"state\":\"" + zustand + "\"";
  daten += "}";

  firebase("POST", "autoven/notifications", daten);
}


void starten() {
  if (zustand == "cooking") {
    Serial.println(">>> laeuft schon");
    return;
  }
  zustand = "cooking";
  startZeit = millis();
  startZeitSenden = true;
  letzteMessung = 0;
  Serial.println(">>> GARVORGANG GESTARTET");
}

void stoppen() {
  zustand = "idle";
  Serial.println(">>> GARVORGANG GESTOPPT");
}


void befehleLesen() {
  String antwort = firebase("GET", "autoven/control", "");
  if (antwort == "" || antwort == "null") return;

  JsonDocument doc;
  deserializeJson(doc, antwort);
  String befehl = doc["command"];
  unsigned long long zeit = doc["issuedAt"];

  // alten Befehl von vor dem Einschalten nicht ausfuehren
  if (ersterAbruf) {
    letzterBefehl = zeit;
    ersterAbruf = false;
    return;
  }
  if (zeit == letzterBefehl) return;   // kein neuer Befehl
  letzterBefehl = zeit;

  Serial.println(">>> Befehl von der App empfangen: " + befehl);
  if (befehl == "start") starten();
  if (befehl == "stop") stoppen();
  letztesSenden = 0;   // neuen Zustand sofort schicken, nicht erst in 10 s
}


void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);   // ESP32-C3: haengt sonst, wenn niemand den Monitor liest
  delay(1500);
  Serial.println("Autoven Test ESP32 <-> Firebase mit DHT22 an D10 ('s' = Start, 'x' = Stop)");

  dht.begin();
  client.setInsecure();   // nur zum Testen: Zertifikat wird nicht geprueft
  http.setReuse(true);    // Verbindung offen lassen
  wlanVerbinden();
}


void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 's') starten();
    if (c == 'x') stoppen();
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WLAN weg!");
    wlanVerbinden();
  }

  // alle 2 Sekunden nachschauen, ob die App einen Befehl geschickt hat
  if (millis() - letzterAbruf >= 2000) {
    letzterAbruf = millis();
    befehleLesen();
  }

  // alle 10 Sekunden: echten Wert messen und schicken
  if (letztesSenden == 0 || millis() - letztesSenden >= 10000) {
    letztesSenden = millis();
    if (messen()) {
      Serial.printf("[%s] DHT22: Temperatur %.1f C  Feuchte %.1f %%\n", zustand.c_str(), temperatur, feuchte);
      liveSenden();
    }
    // bei Sensorfehler wird nichts geschickt -> App zeigt nach 30 s "keine Verbindung"
  }

  // alle 10 Sekunden Messwert mit Zeitstempel speichern, aber nur waehrend "Garen"
  if (zustand == "cooking" && !isnan(temperatur) && (letzteMessung == 0 || millis() - letzteMessung >= 10000)) {
    letzteMessung = millis();
    notificationSenden("measurement", "");
  }
}
