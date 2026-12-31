#include "DHTesp.h"

const int DHT_PIN = 15;
DHTesp dht;

void setup() {
  Serial.begin(115200);
  dht.setup(DHT_PIN, DHTesp::DHT22);
}

void loop() {
  TempAndHumidity mesure = dht.getTempAndHumidity();

  if (dht.getStatus() != 0) {
    Serial.println("Erreur de lecture du capteur");
  } else {
    Serial.print("Temperature : ");
    Serial.print(mesure.temperature, 1);
    Serial.print(" C | Humidite : ");
    Serial.print(mesure.humidity, 1);
    Serial.println(" %");
  }

  delay(2000);
}