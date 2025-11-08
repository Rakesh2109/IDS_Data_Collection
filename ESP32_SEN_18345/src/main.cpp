#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include "SparkFun_VCNL4040_Arduino_Library.h"

// Enable/Disable features (set to 0 to disable)
#define ENABLE_WIFI 1

// I2C Configuration for Qwiic
#define I2C_SDA        21   // Default I2C SDA for Thing Plus ESP32-S3
#define I2C_SCL        22   // Default I2C SCL for Thing Plus ESP32-S3

// Sensor Object
VCNL4040 proximitySensor;

// Sensor status flag
bool sensor_found = false;

// Sensor data storage
struct SensorData {
  uint16_t proximity = 0;
  uint16_t ambient = 0;
  uint16_t white = 0;
  bool objectDetected = false;
  float distance_cm = 0.0;
} sensorData;

// Detection threshold (adjustable)
#define PROXIMITY_THRESHOLD 1000  // Objects closer than this are "detected"

#if ENABLE_WIFI
// WiFi Configuration
const char* ssid = "Reddy";
const char* password = "12345678";
#endif

// Function declarations
void readProximitySensor();
void connectWiFi();
void checkWiFiStatus();
void printSensorData();

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("=== SparkFun Thing Plus ESP32-S3 ===");
  Serial.println("=== Proximity Sensor Monitoring System ===");
  Serial.println("Sensor: SEN-18345 (VCNL4040)");
  Serial.println();

  // Initialize I2C
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);  // 400kHz for VCNL4040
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

  // Initialize VCNL4040
  Serial.println("Initializing VCNL4040 Proximity Sensor...");
  if (proximitySensor.begin(Wire) == false) {
    Serial.println("✗ VCNL4040 sensor NOT found");
    Serial.println("Please check wiring and restart.");
    sensor_found = false;
  } else {
    sensor_found = true;
    Serial.println("✓ VCNL4040 Found at 0x60!");
    
    // Configure sensor
    proximitySensor.powerOnProximity();  // Turn on proximity sensing
    proximitySensor.powerOnAmbient();    // Turn on ambient light sensing
    proximitySensor.powerOnWhite();      // Turn on white light sensing
    
    // Set LED current for proximity (higher = longer range, more power)
    // Options: 50, 75, 100, 120, 140, 160, 180, 200 mA
    proximitySensor.setLEDCurrent(200);  // Max current for best range
    
    // Set proximity integration time (longer = more accurate, slower)
    // Options: 1T, 1.5T, 2T, 2.5T, 3T, 3.5T, 4T, 8T (T = 1/40000 seconds)
    proximitySensor.setProxIntegrationTime(8);  // 8T for best accuracy
    
    // Set ambient integration time
    // Options: 80ms, 160ms, 320ms, 640ms
    proximitySensor.setAmbientIntegrationTime(VCNL4040_ALS_IT_80MS);
    
    Serial.println("  VCNL4040 configured:");
    Serial.println("    - LED Current: 200mA (max range)");
    Serial.println("    - Proximity Integration: 8T");
    Serial.println("    - Ambient Integration: 80ms");
    Serial.println("    - All sensors powered on");
  }

  Serial.println("\n=== Sensor Summary ===");
  Serial.print("VCNL4040 (Proximity/Ambient): ");
  Serial.println(sensor_found ? "ACTIVE" : "INACTIVE");
  Serial.println();

#if ENABLE_WIFI
  if (sensor_found) {
    connectWiFi();
  }
#else
  Serial.println("WiFi disabled (ENABLE_WIFI = 0)");
#endif

  if (sensor_found) {
    Serial.println("\n=== Starting continuous monitoring ===");
    Serial.print("Detection threshold: ");
    Serial.println(PROXIMITY_THRESHOLD);
    Serial.println();
  }
}

void readProximitySensor() {
  if (!sensor_found) return;
  
  // Read proximity (0-65535, higher = closer)
  sensorData.proximity = proximitySensor.getProximity();
  
  // Read ambient light (0-65535 lux)
  sensorData.ambient = proximitySensor.getAmbient();
  
  // Read white light (0-65535)
  sensorData.white = proximitySensor.getWhite();
  
  // Determine if object is detected
  sensorData.objectDetected = (sensorData.proximity > PROXIMITY_THRESHOLD);
  
  // Estimate distance (rough approximation, requires calibration)
  // VCNL4040 proximity is inverse: higher value = closer object
  if (sensorData.proximity > 100) {
    // Very rough approximation: distance in cm
    // This needs calibration for your specific setup
    sensorData.distance_cm = 15.0 - (sensorData.proximity / 4000.0) * 15.0;
    if (sensorData.distance_cm < 0) sensorData.distance_cm = 0;
  } else {
    sensorData.distance_cm = 999.0;  // Out of range
  }
}

void printSensorData() {
  Serial.println("========================================");
  Serial.println("     PROXIMITY SENSOR READING");
  Serial.println("========================================");
  
  if (sensor_found) {
    Serial.println("\n[VCNL4040 - Proximity & Ambient Light]");
    
    Serial.print("  📏 Proximity:   ");
    Serial.print(sensorData.proximity);
    Serial.print(" (Raw)");
    
    if (sensorData.objectDetected) {
      Serial.println(" ⚠️  OBJECT DETECTED!");
    } else {
      Serial.println(" (Clear)");
    }
    
    if (sensorData.distance_cm < 999.0) {
      Serial.print("  📐 Distance:    ~");
      Serial.print(sensorData.distance_cm, 1);
      Serial.println(" cm (estimated)");
    } else {
      Serial.println("  📐 Distance:    Out of range");
    }
    
    Serial.print("  💡 Ambient:     ");
    Serial.print(sensorData.ambient);
    Serial.print(" lux");
    
    if (sensorData.ambient < 100) {
      Serial.println(" (Dark)");
    } else if (sensorData.ambient < 1000) {
      Serial.println(" (Dim)");
    } else if (sensorData.ambient < 10000) {
      Serial.println(" (Normal)");
    } else {
      Serial.println(" (Bright)");
    }
    
    Serial.print("  ⚪ White Light: ");
    Serial.println(sensorData.white);
    
    // Detection status
    Serial.print("\n  Status: ");
    if (sensorData.objectDetected) {
      Serial.println("🔴 DETECTING OBJECT");
    } else {
      Serial.println("🟢 AREA CLEAR");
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
  if (!sensor_found) {
    Serial.println("⚠️  No sensor detected. Please check connections.");
    delay(5000);
    return;
  }
  
  static unsigned long lastRead = 0;
  unsigned long currentTime = millis();
  
  // Read sensor every 500ms for responsive detection
  if (currentTime - lastRead >= 500) {
    lastRead = currentTime;
    
    readProximitySensor();
    
    // Print full data every 2 seconds
    static unsigned long lastPrint = 0;
    if (currentTime - lastPrint >= 2000) {
      lastPrint = currentTime;
      printSensorData();
      
#if ENABLE_WIFI
      checkWiFiStatus();
#endif
    }
    
    // Quick detection notification (every 500ms)
    static bool lastDetectionState = false;
    if (sensorData.objectDetected != lastDetectionState) {
      lastDetectionState = sensorData.objectDetected;
      if (sensorData.objectDetected) {
        Serial.println("🚨 DETECTION: Object entered proximity zone!");
      } else {
        Serial.println("✅ CLEAR: Object left proximity zone");
      }
    }
  }
}
