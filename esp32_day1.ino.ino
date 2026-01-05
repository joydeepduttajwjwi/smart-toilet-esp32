#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "iQOO Neo7";
const char* password = "joypro123";
const char* serverUrl = "http://webhook.site/65ed6474-a6b6-4f03-bcca-d655c9aa272e";

unsigned long lastPost = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Booting...");
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (millis() - lastPost > 30000) {
    lastPost = millis();
    sendHeartbeat();
  }
}

void sendHeartbeat() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"device\":\"ESP32\",\"status\":\"alive\"}";
    int httpCode = http.POST(payload);

    Serial.print("HTTP Response Code: ");
    Serial.println(httpCode);

    http.end();
  } else {
    Serial.println("WiFi Disconnected");
  }
}


