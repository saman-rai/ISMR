#include <SPI.h>
#include <LoRa.h>
#include <DHT.h>

#define SS_PIN 10
#define RST_PIN 9
#define DIO0_PIN 2

#define DHTPIN 3
#define DHTTYPE DHT22

#define LIGHT_SENSOR_PIN A0
#define MOISTURE_SENSOR_PIN A1

DHT dht(DHTPIN, DHTTYPE);

unsigned long previousMillis = 0;
const long interval = 10000; // 10 seconds

void setup() {
  Serial.begin(115200);
  while (!Serial);

  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);

  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }

  dht.begin();

  Serial.println("LoRa Transmitter (Timed) ready!");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
    int lightLevel = analogRead(LIGHT_SENSOR_PIN);
    int moistureLevel = analogRead(MOISTURE_SENSOR_PIN);

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Failed to read from DHT sensor!");
      return;
    }

    String sensorData = "Temp: " + String(temperature, 1) +
                        ", Hum: " + String(humidity, 1) +
                        ", Light: " + String(lightLevel) +
                        ", Moisture: " + String(moistureLevel);

    Serial.println("Sending sensor data...");
    Serial.println(sensorData);

    LoRa.beginPacket();
    LoRa.print(sensorData);
    LoRa.endPacket();
  }
}
