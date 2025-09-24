#include <SPI.h>
#include <LoRa.h>
#include <WiFi.h>
#include <HTTPClient.h>

// LoRa module pins for ESP32
#define SS_PIN    5
#define RST_PIN   14
#define DIO0_PIN  2
#define LORA_BAND 433E6

// WiFi credentials
const char* ssid = "Saman";
const char* password = "bottleofwater";

// Server URL
// const char* serverURL = "http://112.123.12/receiveData.php";

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Connect to WiFi
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  int wifiAttempt = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    wifiAttempt++;
    if (wifiAttempt > 60) { // ~30 seconds timeout
      Serial.println("\nFailed to connect to WiFi!");
      return;
    }
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Gateway IP (Router IP): ");
  Serial.println(WiFi.gatewayIP());

  // Setup LoRa
  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
  if (!LoRa.begin(LORA_BAND)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }

  Serial.println("LoRa initialized.");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String receivedData = "";
    while (LoRa.available()) {
      receivedData += (char)LoRa.read();
    }

    Serial.print("Received LoRa data: ");
    Serial.println(receivedData);

    // Send received data to HTTP server
    // if (WiFi.status() == WL_CONNECTED) {
    //   HTTPClient http;

    //   http.begin(serverURL);
    //   http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    //   // Prepare POST data
    //   String postData = "data=" + receivedData;

    //   int httpResponseCode = http.POST(postData);

    //   if (httpResponseCode > 0) {
    //     String response = http.getString();
    //     Serial.print("HTTP Response code: ");
    //     Serial.println(httpResponseCode);
    //     Serial.print("Server response: ");
    //     Serial.println(response);
    //   } else {
    //     Serial.print("Error on sending POST: ");
    //     Serial.println(httpResponseCode);
    //   }

    //   http.end();
    // } else {
    //   Serial.println("WiFi not connected. Cannot send data.");
    // }

    Serial.println("-----------------------");
  }
}
