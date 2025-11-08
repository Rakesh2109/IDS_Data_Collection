#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include "SparkFunCCS811.h"
#include "SparkFunBME280.h"

// Enable/Disable features (set to 0 to disable)
#define ENABLE_WIFI 1

// I2C Configuration for Qwiic
#define I2C_SDA        21   // Default I2C SDA for Thing Plus ESP32-S3
#define I2C_SCL        22   // Default I2C SCL for Thing Plus ESP32-S3

// Sensor Objects
CCS811 ccs811(0x5B);  // CCS811 I2C address (default 0x5B)
BME280 bme280;        // BME280 sensor object

// Sensor status flags
bool ccs811_found = false;
bool bme280_found = false;

// Sensor data storage
struct SensorData {
  // BME280
  float temperature = 0.0;
  float humidity = 0.0;
  float pressure = 0.0;
  float altitude = 0.0;
  
  // CCS811
  uint16_t co2 = 0;
  uint16_t tvoc = 0;
} sensorData;

#if ENABLE_WIFI
// WiFi Configuration
const char* ssid = "Reddy";
const char* password = "12345678";
#endif

// Function declarations
void readBME280();
void readCCS811();
void connectWiFi();
void checkWiFiStatus();
void printSensorData();

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("=== SparkFun Thing Plus ESP32-S3 ===");
  Serial.println("=== Environmental Monitoring System ===");
  Serial.println("Sensor: SEN-15219 (CCS811 + BME280)");
  Serial.println();

  // Initialize I2C
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(100000);  // 100kHz for compatibility
  Serial.println("I2C initialized on pins SDA:21, SCL:22");
  
  // Scan I2C bus
  Serial.println("\nScanning I2C bus...");
  int deviceCount = 0;
  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    byte error = Wire.endTransmission();
    if (error == 0) {
      Serial.print("  Device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
      deviceCount++;
    }
  }
  Serial.print("Total devices found: ");
  Serial.println(deviceCount);
  Serial.println();

  // Initialize BME280
  Serial.println("Initializing BME280 (Temperature/Humidity/Pressure)...");
  bme280.setI2CAddress(0x77);  // Try 0x77 first
  if (bme280.beginI2C(Wire) == false) {
    Serial.println("  Trying alternate address 0x76...");
    bme280.setI2CAddress(0x76);
    if (bme280.beginI2C(Wire) == false) {
      Serial.println("✗ BME280 sensor NOT found");
      bme280_found = false;
    } else {
      bme280_found = true;
      Serial.println("✓ BME280 Found at 0x76!");
    }
  } else {
    bme280_found = true;
    Serial.println("✓ BME280 Found at 0x77!");
  }

  if (bme280_found) {
    // Configure BME280 for indoor navigation
    bme280.setFilter(1);  // 0 to 4 is valid. Filter coefficient
    bme280.setStandbyTime(0);  // 0 to 7 valid. Time between readings
    bme280.setTempOverSample(1);  // 0 to 16 are valid. 0 disables temp sensing
    bme280.setPressureOverSample(1);  // 0 to 16 are valid. 0 disables pressure sensing
    bme280.setHumidityOverSample(1);  // 0 to 16 are valid. 0 disables humidity sensing
    Serial.println("  BME280 configured");
  }

  // Initialize CCS811
  Serial.println("\nInitializing CCS811 (Air Quality - CO2/TVOC)...");
  CCS811Core::CCS811_Status_e returnCode = ccs811.beginWithStatus(Wire);
  
  if (returnCode == CCS811Core::CCS811_Stat_SUCCESS) {
    ccs811_found = true;
    Serial.println("✓ CCS811 Found at 0x5B!");
    
    // Set CCS811 drive mode to 1 second intervals
    ccs811.setDriveMode(1);  // Mode 1: read every 1 second
    Serial.println("  CCS811 configured (1 sec mode)");
    
    // Wait for sensor to be ready
    Serial.println("  Warming up CCS811 (20 seconds)...");
    delay(20000);
    Serial.println("  CCS811 ready!");
  } else {
    ccs811_found = false;
    Serial.print("✗ CCS811 NOT found. Error code: ");
    Serial.println(returnCode);
  }

  Serial.println("\n=== Sensor Summary ===");
  Serial.print("BME280 (Temp/Humidity/Pressure): ");
  Serial.println(bme280_found ? "ACTIVE" : "INACTIVE");
  Serial.print("CCS811 (Air Quality CO2/TVOC):   ");
  Serial.println(ccs811_found ? "ACTIVE" : "INACTIVE");
  Serial.println();

  if (!bme280_found && !ccs811_found) {
    Serial.println("⚠️  WARNING: No sensors detected!");
    Serial.println("Please check connections and restart.");
  }

#if ENABLE_WIFI
  connectWiFi();
#else
  Serial.println("WiFi disabled (ENABLE_WIFI = 0)");
#endif

  Serial.println("\n=== Starting continuous monitoring ===\n");
}

void readBME280() {
  if (!bme280_found) return;
  
  sensorData.temperature = bme280.readTempC();
  sensorData.humidity = bme280.readFloatHumidity();
  sensorData.pressure = bme280.readFloatPressure() / 100.0F;  // Convert to hPa
  sensorData.altitude = bme280.readFloatAltitudeMeters();
}

void readCCS811() {
  if (!ccs811_found) return;
  
  // Check if data is available
  if (ccs811.dataAvailable()) {
    ccs811.readAlgorithmResults();
    sensorData.co2 = ccs811.getCO2();
    sensorData.tvoc = ccs811.getTVOC();
    
    // Provide environmental data to CCS811 for better accuracy
    if (bme280_found) {
      ccs811.setEnvironmentalData(sensorData.humidity, sensorData.temperature);
    }
  }
}

void printSensorData() {
  Serial.println("========================================");
  Serial.println("     ENVIRONMENTAL SENSOR READING");
  Serial.println("========================================");
  
  if (bme280_found) {
    Serial.println("\n[BME280 - Environmental Sensor]");
    Serial.print("  🌡️  Temperature: ");
    Serial.print(sensorData.temperature, 2);
    Serial.println(" °C");
    
    Serial.print("  💧 Humidity:    ");
    Serial.print(sensorData.humidity, 2);
    Serial.println(" %");
    
    Serial.print("  🌍 Pressure:    ");
    Serial.print(sensorData.pressure, 2);
    Serial.println(" hPa");
    
    Serial.print("  📏 Altitude:    ");
    Serial.print(sensorData.altitude, 2);
    Serial.println(" m");
  }
  
  if (ccs811_found) {
    Serial.println("\n[CCS811 - Air Quality Sensor]");
    Serial.print("  🏭 CO2:         ");
    Serial.print(sensorData.co2);
    Serial.print(" ppm");
    
    // CO2 level interpretation
    if (sensorData.co2 < 400) {
      Serial.println(" (Outdoor air)");
    } else if (sensorData.co2 < 1000) {
      Serial.println(" (Good)");
    } else if (sensorData.co2 < 2000) {
      Serial.println(" (Acceptable)");
    } else if (sensorData.co2 < 5000) {
      Serial.println(" (Poor - Ventilate!)");
    } else {
      Serial.println(" (Hazardous!)");
    }
    
    Serial.print("  🧪 TVOC:        ");
    Serial.print(sensorData.tvoc);
    Serial.print(" ppb");
    
    // TVOC level interpretation
    if (sensorData.tvoc < 220) {
      Serial.println(" (Excellent)");
    } else if (sensorData.tvoc < 660) {
      Serial.println(" (Good)");
    } else if (sensorData.tvoc < 2200) {
      Serial.println(" (Moderate)");
    } else if (sensorData.tvoc < 5500) {
      Serial.println(" (Poor)");
    } else {
      Serial.println(" (Unhealthy)");
    }
  }
  
  Serial.println("========================================\n");
}

#if ENABLE_WIFI
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false);
  WiFi.persistent(false);
  
  Serial.print("🔗 Trying WiFi connection (2 attempts only): ");
  Serial.println(ssid);
  
  for (int try_count = 1; try_count <= 2; try_count++) {
    Serial.print("Attempt ");
    Serial.print(try_count);
    Serial.print("/2: ");
    
    WiFi.begin(ssid, password);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 10) {
      delay(500);
      Serial.print(".");
      attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println();
      Serial.println("✓ WiFi connected!");
      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());
      return;
    } else {
      Serial.println(" Failed");
      WiFi.disconnect();
      delay(1000);
    }
  }
  
  Serial.println("✗ WiFi connection failed after 2 attempts - giving up");
}

void checkWiFiStatus() {
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck > 60000) {
    lastCheck = millis();
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("📶 WiFi Status: Connected (LOCAL ONLY) | RSSI: ");
      Serial.print(WiFi.RSSI());
      Serial.print(" dBm | IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("📶 WiFi Status: Disconnected (no auto-reconnect)");
    }
  }
}
#endif

void loop() {
  static unsigned long lastRead = 0;
  unsigned long currentTime = millis();
  
  // Read sensors every 10 seconds (CCS811 needs time between reads)
  if (currentTime - lastRead >= 10000) {
    lastRead = currentTime;
    
    // Read BME280 first (provides environmental data to CCS811)
    readBME280();
    
    // Small delay between sensor reads
    delay(100);
    
    // Read CCS811
    readCCS811();
    
    // Print all data
    printSensorData();
    
#if ENABLE_WIFI
    checkWiFiStatus();
#endif
  }
  
  // Check for CCS811 errors
  if (ccs811_found && ccs811.checkForStatusError()) {
    Serial.print("⚠️  CCS811 Error: ");
    Serial.println(ccs811.getErrorRegister(), HEX);
  }
  
  delay(1000);  // Small delay to prevent tight loop
}
