#include <WiFi.h>
#include "DHTesp.h"

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

const int DHT_PIN = 15;
const unsigned long INTERVALLE = 5000;

DHTesp dht;
unsigned long derniereMesure = 0;

void connecterWifi() {
  Serial.print("Connexion Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" OK");
  Serial.print("Adresse IP : ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  connecterWifi();
}

void loop() {
  unsigned long maintenant = millis();

  if (maintenant - derniereMesure >= INTERVALLE) {
    derniereMesure = maintenant;

    TempAndHumidity mesure = dht.getTempAndHumidity();

    if (dht.getStatus() != 0) {
      Serial.println("Erreur de lecture du capteur");
      return;
    }

    Serial.printf("Temperature : %.1f C | Humidite : %.1f %%\n",
                  mesure.temperature, mesure.humidity);
  }
}
