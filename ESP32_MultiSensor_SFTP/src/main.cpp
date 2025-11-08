#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include "SparkFunCCS811.h"
#include "SparkFunBME280.h"
#include "SparkFun_VCNL4040_Arduino_Library.h"
#include "SparkFun_Qwiic_PIR.h"

// Enable/Disable features (set to 0 to disable)
#define ENABLE_WIFI 1

// Enable/Disable individual sensors
#define ENABLE_ENVIRONMENTAL 1  // CCS811 + BME280
#define ENABLE_PROXIMITY 1      // VCNL4040
#define ENABLE_PIR 1            // PIR Motion

// I2C Configuration for Qwiic
#define I2C_SDA        21   // Default I2C SDA for Thing Plus ESP32-S3
#define I2C_SCL        22   // Default I2C SCL for Thing Plus ESP32-S3

// Sensor Objects
CCS811 ccs811(0x5B);
BME280 bme280;
VCNL4040 proximitySensor;
QwiicPIR pir;

// Sensor status flags
bool ccs811_found = false;
bool bme280_found = false;
bool proximity_found = false;
bool pir_found = false;

// Sensor data storage
struct SensorData {
  // BME280 Environmental
  float temperature = 0.0;
  float humidity = 0.0;
  float pressure = 0.0;
  float altitude = 0.0;
  
  // CCS811 Air Quality
  uint16_t co2 = 0;
  uint16_t tvoc = 0;
  
  // VCNL4040 Proximity
  uint16_t proximity = 0;
  uint16_t ambient = 0;
  uint16_t white = 0;
  bool objectDetected = false;
  
  // PIR Motion
  uint16_t motionCount = 0;
  unsigned long lastMotionTime = 0;
  bool motionDetected = false;
} sensorData;

#if ENABLE_WIFI
// WiFi Configuration
const char* ssid = "Reddy";
const char* password = "12345678";
#endif

// Timing variables
unsigned long sessionStartTime = 0;

// Function declarations
void initializeSensors();
void readEnvironmentalSensors();
void readProximitySensor();
void readPIRSensor();
void printAllSensorData();
void connectWiFi();
void checkWiFiStatus();

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("╔════════════════════════════════════════╗");
  Serial.println("║   SparkFun Multi-Sensor System        ║");
  Serial.println("║   Thing Plus ESP32-S3 + Qwiic Hub      ║");
  Serial.println("╚════════════════════════════════════════╝");
  Serial.println();
  Serial.println("Sensors:");
  Serial.println("  1. CCS811 + BME280 (Environmental)");
  Serial.println("  2. VCNL4040 (Proximity)");
  Serial.println("  3. PIR EKMC4607112K (Motion)");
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

  // Initialize all sensors
  initializeSensors();

  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║         SENSOR SUMMARY                 ║");
  Serial.println("╚════════════════════════════════════════╝");
  Serial.print("BME280 (Temp/Humidity/Pressure): ");
  Serial.println(bme280_found ? "✓ ACTIVE" : "✗ INACTIVE");
  Serial.print("CCS811 (Air Quality CO2/TVOC):   ");
  Serial.println(ccs811_found ? "✓ ACTIVE" : "✗ INACTIVE");
  Serial.print("VCNL4040 (Proximity/Ambient):    ");
  Serial.println(proximity_found ? "✓ ACTIVE" : "✗ INACTIVE");
  Serial.print("PIR (Motion Detection):          ");
  Serial.println(pir_found ? "✓ ACTIVE" : "✗ INACTIVE");
  Serial.println();

  if (!bme280_found && !ccs811_found && !proximity_found && !pir_found) {
    Serial.println("⚠️  WARNING: No sensors detected!");
    Serial.println("Please check connections and restart.");
  }

#if ENABLE_WIFI
  connectWiFi();
#else
  Serial.println("WiFi disabled (ENABLE_WIFI = 0)");
#endif

  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║   Starting Continuous Monitoring       ║");
  Serial.println("╚════════════════════════════════════════╝\n");
  
  sessionStartTime = millis();
}

void initializeSensors() {
#if ENABLE_ENVIRONMENTAL
  // Initialize BME280
  Serial.println("Initializing BME280...");
  bme280.setI2CAddress(0x77);
  if (bme280.beginI2C(Wire) == false) {
    Serial.println("  Trying alternate address 0x76...");
    bme280.setI2CAddress(0x76);
    if (bme280.beginI2C(Wire) == false) {
      Serial.println("✗ BME280 NOT found");
      bme280_found = false;
    } else {
      bme280_found = true;
      Serial.println("✓ BME280 Found at 0x76!");
      bme280.setFilter(1);
      bme280.setStandbyTime(0);
      bme280.setTempOverSample(1);
      bme280.setPressureOverSample(1);
      bme280.setHumidityOverSample(1);
    }
  } else {
    bme280_found = true;
    Serial.println("✓ BME280 Found at 0x77!");
    bme280.setFilter(1);
    bme280.setStandbyTime(0);
    bme280.setTempOverSample(1);
    bme280.setPressureOverSample(1);
    bme280.setHumidityOverSample(1);
  }

  // Initialize CCS811
  Serial.println("\nInitializing CCS811...");
  CCS811Core::CCS811_Status_e returnCode = ccs811.beginWithStatus(Wire);
  if (returnCode == CCS811Core::CCS811_Stat_SUCCESS) {
    ccs811_found = true;
    Serial.println("✓ CCS811 Found at 0x5B!");
    ccs811.setDriveMode(1);
    Serial.println("  Warming up CCS811 (20 seconds)...");
    delay(20000);
    Serial.println("  CCS811 ready!");
  } else {
    ccs811_found = false;
    Serial.println("✗ CCS811 NOT found");
  }
#endif

#if ENABLE_PROXIMITY
  // Initialize VCNL4040
  Serial.println("\nInitializing VCNL4040 Proximity...");
  if (proximitySensor.begin(Wire) == false) {
    Serial.println("✗ VCNL4040 NOT found");
    proximity_found = false;
  } else {
    proximity_found = true;
    Serial.println("✓ VCNL4040 Found at 0x60!");
    proximitySensor.powerOnProximity();
    proximitySensor.powerOnAmbient();
    proximitySensor.powerOnWhite();
    proximitySensor.setLEDCurrent(200);
    proximitySensor.setProxIntegrationTime(8);
    Serial.println("  VCNL4040 configured");
  }
#endif

#if ENABLE_PIR
  // Initialize PIR
  Serial.println("\nInitializing Qwiic PIR Motion...");
  if (pir.begin() == false) {
    Serial.println("✗ Qwiic PIR NOT found");
    pir_found = false;
  } else {
    pir_found = true;
    Serial.println("✓ Qwiic PIR Found at 0x12!");
    pir.setDebounceTime(2);
    pir.clearEventBits();
    Serial.println("  PIR warm-up (30 seconds)...");
    for (int i = 30; i > 0; i--) {
      Serial.print(i);
      Serial.print("... ");
      if (i % 10 == 0 || i <= 5) Serial.println();
      delay(1000);
    }
    Serial.println("\n  PIR ready!");
  }
#endif
}

void readEnvironmentalSensors() {
  if (!bme280_found && !ccs811_found) return;
  
  // Read BME280
  if (bme280_found) {
    sensorData.temperature = bme280.readTempC();
    sensorData.humidity = bme280.readFloatHumidity();
    sensorData.pressure = bme280.readFloatPressure() / 100.0F;
    sensorData.altitude = bme280.readFloatAltitudeMeters();
  }
  
  // Read CCS811
  if (ccs811_found && ccs811.dataAvailable()) {
    ccs811.readAlgorithmResults();
    sensorData.co2 = ccs811.getCO2();
    sensorData.tvoc = ccs811.getTVOC();
    
    if (bme280_found) {
      ccs811.setEnvironmentalData(sensorData.humidity, sensorData.temperature);
    }
  }
}

void readProximitySensor() {
  if (!proximity_found) return;
  
  sensorData.proximity = proximitySensor.getProximity();
  sensorData.ambient = proximitySensor.getAmbient();
  sensorData.white = proximitySensor.getWhite();
  sensorData.objectDetected = (sensorData.proximity > 1000);
}

void readPIRSensor() {
  if (!pir_found) return;
  
  if (pir.objectDetected()) {
    static unsigned long lastDetection = 0;
    unsigned long currentTime = millis();
    
    if (currentTime - lastDetection >= 1000) {
      lastDetection = currentTime;
      sensorData.motionCount++;
      sensorData.lastMotionTime = currentTime;
      sensorData.motionDetected = true;
      
      Serial.println("\n🚨 MOTION DETECTED! 🚨");
      Serial.print("  Detection #");
      Serial.println(sensorData.motionCount);
      
      pir.clearEventBits();
    }
  } else {
    sensorData.motionDetected = false;
  }
}

void printAllSensorData() {
  Serial.println("\n════════════════════════════════════════════════════");
  Serial.println("           MULTI-SENSOR SYSTEM READING");
  Serial.println("════════════════════════════════════════════════════");
  
  // Environmental Data
  if (bme280_found || ccs811_found) {
    Serial.println("\n[ENVIRONMENTAL SENSORS]");
    
    if (bme280_found) {
      Serial.print("  🌡️  Temperature:  ");
      Serial.print(sensorData.temperature, 2);
      Serial.println(" °C");
      
      Serial.print("  💧 Humidity:     ");
      Serial.print(sensorData.humidity, 2);
      Serial.println(" %");
      
      Serial.print("  🌍 Pressure:     ");
      Serial.print(sensorData.pressure, 2);
      Serial.println(" hPa");
      
      Serial.print("  📏 Altitude:     ");
      Serial.print(sensorData.altitude, 2);
      Serial.println(" m");
    }
    
    if (ccs811_found) {
      Serial.print("  🏭 CO2:          ");
      Serial.print(sensorData.co2);
      Serial.print(" ppm");
      if (sensorData.co2 < 1000) Serial.println(" (Good)");
      else if (sensorData.co2 < 2000) Serial.println(" (Acceptable)");
      else Serial.println(" (Poor - Ventilate!)");
      
      Serial.print("  🧪 TVOC:         ");
      Serial.print(sensorData.tvoc);
      Serial.print(" ppb");
      if (sensorData.tvoc < 220) Serial.println(" (Excellent)");
      else if (sensorData.tvoc < 660) Serial.println(" (Good)");
      else Serial.println(" (Moderate)");
    }
  }
  
  // Proximity Data
  if (proximity_found) {
    Serial.println("\n[PROXIMITY SENSOR]");
    Serial.print("  📏 Proximity:    ");
    Serial.print(sensorData.proximity);
    if (sensorData.objectDetected) {
      Serial.println(" ⚠️  OBJECT DETECTED");
    } else {
      Serial.println(" (Clear)");
    }
    
    Serial.print("  💡 Ambient:      ");
    Serial.print(sensorData.ambient);
    Serial.println(" lux");
    
    Serial.print("  ⚪ White Light:  ");
    Serial.println(sensorData.white);
  }
  
  // PIR Motion Data
  if (pir_found) {
    Serial.println("\n[MOTION SENSOR]");
    Serial.print("  📊 Detections:   ");
    Serial.println(sensorData.motionCount);
    
    if (sensorData.lastMotionTime > 0) {
      unsigned long timeSince = (millis() - sensorData.lastMotionTime) / 1000;
      Serial.print("  🕐 Last Motion:  ");
      Serial.print(timeSince);
      Serial.println(" seconds ago");
    } else {
      Serial.println("  🕐 Last Motion:  No motion detected yet");
    }
    
    Serial.print("  Status:          ");
    if (sensorData.motionDetected || pir.isObjectDetected()) {
      Serial.println("🔴 MOTION ACTIVE");
    } else {
      Serial.println("🟢 NO MOTION");
    }
  }
  
  // Session Statistics
  unsigned long elapsedSeconds = (millis() - sessionStartTime) / 1000;
  Serial.println("\n[SESSION INFO]");
  Serial.print("  Runtime:         ");
  Serial.print(elapsedSeconds / 60);
  Serial.print(" min ");
  Serial.print(elapsedSeconds % 60);
  Serial.println(" sec");
  
  if (pir_found && elapsedSeconds > 60 && sensorData.motionCount > 0) {
    float rate = (float)sensorData.motionCount / (elapsedSeconds / 60.0);
    Serial.print("  Motion Rate:     ");
    Serial.print(rate, 2);
    Serial.println(" events/minute");
  }
  
  Serial.println("════════════════════════════════════════════════════\n");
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
      Serial.print("📶 WiFi: Connected | RSSI: ");
      Serial.print(WiFi.RSSI());
      Serial.print(" dBm | IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("📶 WiFi: Disconnected");
    }
  }
}
#endif

void loop() {
  static unsigned long lastRead = 0;
  unsigned long currentTime = millis();
  
  // Check PIR continuously for fast response
  readPIRSensor();
  
  // Read all sensors every 10 seconds
  if (currentTime - lastRead >= 10000) {
    lastRead = currentTime;
    
    readEnvironmentalSensors();
    readProximitySensor();
    
    printAllSensorData();
    
#if ENABLE_WIFI
    checkWiFiStatus();
#endif
  }
  
  // Check for CCS811 errors
  if (ccs811_found && ccs811.checkForStatusError()) {
    Serial.print("⚠️  CCS811 Error: ");
    Serial.println(ccs811.getErrorRegister(), HEX);
  }
  
  delay(100);
}
