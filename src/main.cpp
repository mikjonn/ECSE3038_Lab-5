#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* serverURL = "https://ecse3038-lab5-tester-2026.onrender.com/api/sensor";
const char* apiKey = "Gael#1014";
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n--- ESP32 Sensor Lab Starting ---");
  
  dht.begin();
  Serial.println("DHT22 initialized");
  
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("ERROR: WiFi disconnected!");
    delay(5000);
    return;
  }
  
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("ERROR: Failed to read from DHT sensor!");
    delay(2000);
    return;
  }
  
  if (temperature < -40 || temperature > 80 || humidity < 0 || humidity > 100) {
    Serial.println("ERROR: Sensor readings out of range!");
    delay(2000);
    return;
  }
  
  Serial.println("\n--- Sensor Reading ---");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
  
  StaticJsonDocument<256> doc;
  doc["sensor_type"] = "DHT22";
  
  JsonObject values = doc.createNestedObject("values");
  values["temperature"] = temperature;
  values["humidity"] = humidity;
  
  String jsonBody;
  serializeJson(doc, jsonBody);
  
  Serial.println("JSON Body: " + jsonBody);
  
  HTTPClient http;
  http.begin(serverURL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("api-key", apiKey);
  
  int httpResponseCode = http.POST(jsonBody);
  
  Serial.print("HTTP Response Code: ");
  Serial.println(httpResponseCode);
  
  if (httpResponseCode == 201) {
    Serial.println("SUCCESS: Data sent to server!");
    String response = http.getString();
    Serial.println("Server Response: " + response);
  } else if (httpResponseCode == 400) {
    Serial.println("ERROR: Bad Request - Check API key");
  } else if (httpResponseCode > 0) {
    Serial.println("ERROR: Unexpected response");
    Serial.println(http.getString());
  } else {
    Serial.println("ERROR: Failed to connect to server");
  }
  
  http.end();
  delay(3000);
}
