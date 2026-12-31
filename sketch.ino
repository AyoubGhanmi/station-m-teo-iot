#include <WiFi.h>
#include <DHTesp.h>
#include <PubSubClient.h>

const char* MQTT_SERVEUR = "broker.hivemq.com";
const char* TOPIC_TEMP = "ayoub/meteo/temp";
const char* TOPIC_HUM  = "ayoub/meteo/hum";
const char* wifi_ssid = "Wokwi-GUEST";
const char* wifi_pass = "";
const int DHT_PIN = 15;
const unsigned long intervalle = 5000;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

DHTesp dht;
unsigned long derniereMesure = 0;

void connecterWiFi() {
  Serial.print("Connexion wifi");
  WiFi.begin(wifi_ssid, wifi_pass, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("ok");
  Serial.print("Adresse IP: ");
  Serial.println(WiFi.localIP());
}

void connecterMQTT() {
  while (!mqtt.connected()) {
    String id = "esp32-ayoub-" + String(random(0xffff), HEX);
    Serial.print("Connexion MQTT...");
    if (mqtt.connect(id.c_str())) {
      Serial.println(" OK");
    } else {
      Serial.print(" echec, code ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  connecterWiFi();
  mqtt.setServer(MQTT_SERVEUR, 1883);
}

void loop() {
  if (!mqtt.connected()) connecterMQTT();
  mqtt.loop();

  unsigned long maintenant = millis();
  if (maintenant - derniereMesure >= intervalle) {
    derniereMesure = maintenant;
    TempAndHumidity mesure = dht.getTempAndHumidity();
    if (dht.getStatus() != 0) {
      Serial.println("Erreur de lecture du capteur");
      return;
    }
    Serial.printf("Temperature : %.1f C | Humidite : %.1f %%\n",
                  mesure.temperature, mesure.humidity);
    mqtt.publish(TOPIC_TEMP, String(mesure.temperature, 1).c_str());
    mqtt.publish(TOPIC_HUM,  String(mesure.humidity, 1).c_str());
  }
}
