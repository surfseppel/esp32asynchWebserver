#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

// WiFi credentials - CHANGE THESE!
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

// Create BME280 sensor object
Adafruit_BME280 bme;

// Sensor data structure
struct SensorData {
  float temperature;
  float humidity;
  float pressure;
  unsigned long timestamp;
};

SensorData currentData;

// BME280 I2C address (0x76 or 0x77)
#define BME280_ADDRESS 0x76

// Function to read sensor data
void readSensorData() {
  currentData.temperature = bme.readTemperature();
  currentData.humidity = bme.readHumidity();
  currentData.pressure = bme.readPressure() / 100.0F; // Convert to hPa
  currentData.timestamp = millis();
}

// Initialize BME280 sensor
bool initBME280() {
  if (!bme.begin(BME280_ADDRESS)) {
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    return false;
  }
  Serial.println("BME280 sensor initialized successfully!");
  return true;
}

// Initialize SPIFFS
void initSPIFFS() {
  if (!SPIFFS.begin(true)) {
    Serial.println("An error occurred while mounting SPIFFS");
    return;
  }
  Serial.println("SPIFFS mounted successfully");
}

// Initialize WiFi
void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi ..");
  
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  
  Serial.println();
  Serial.println(WiFi.localIP());
}

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  delay(1000);
  
  // Initialize I2C
  Wire.begin();
  
  // Initialize BME280
  if (!initBME280()) {
    Serial.println("Failed to initialize BME280. Check connections!");
    while(1) delay(10);
  }
  
  // Initialize SPIFFS
  initSPIFFS();
  
  // Initialize WiFi
  initWiFi();
  
  // Route for root / web page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/index.html", "text/html");
  });
  
  // Route to load style.css file
  server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/style.css", "text/css");
  });
  
  // API endpoint to get sensor data as JSON
  server.on("/api/data", HTTP_GET, [](AsyncWebServerRequest *request){
    readSensorData();
    String json = "{";
    json += "\"temperature\":" + String(currentData.temperature, 2) + ",";
    json += "\"humidity\":" + String(currentData.humidity, 2) + ",";
    json += "\"pressure\":" + String(currentData.pressure, 2) + ",";
    json += "\"timestamp\":" + String(currentData.timestamp);
    json += "}";
    request->send(200, "application/json", json);
  });
  
  // Start server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // The AsyncWebServer handles requests asynchronously
  // We just need to read sensor data periodically
  delay(2000); // Read sensor every 2 seconds
}
