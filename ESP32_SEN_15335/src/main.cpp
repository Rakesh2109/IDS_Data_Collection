#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include "SparkFun_Qwiic_PIR.h"

// Enable/Disable features (set to 0 to disable)
#define ENABLE_WIFI 1

// I2C Configuration for Qwiic
#define I2C_SDA        21   // Default I2C SDA for Thing Plus ESP32-S3
#define I2C_SCL        22   // Default I2C SCL for Thing Plus ESP32-S3

// PIR Sensor Object
QwiicPIR pir;

// Sensor status flag
bool sensor_found = false;

// Motion tracking variables
uint16_t motionCount = 0;
unsigned long lastMotionTime = 0;
unsigned long sessionStartTime = 0;

// Detection settings
#define DEBOUNCE_TIME 1000    // Minimum time between detections (ms)

#if ENABLE_WIFI
// WiFi Configuration
const char* ssid = "Reddy";
const char* password = "12345678";
#endif

// Function declarations
void checkMotion();
void connectWiFi();
void checkWiFiStatus();
void printStatus();
void printStatistics();

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("=== SparkFun Thing Plus ESP32-S3 ===");
  Serial.println("=== PIR Motion Detection System ===");
  Serial.println("Sensor: SEN-15335 (EKMC4607112K)");
  Serial.println();

  // Initialize I2C
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(100000);  // 100kHz for PIR sensor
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

  // Initialize PIR Sensor
  Serial.println("Initializing Qwiic PIR Motion Sensor...");
  if (pir.begin() == false) {
    Serial.println("✗ Qwiic PIR sensor NOT found");
    Serial.println("Please check wiring and restart.");
    sensor_found = false;
  } else {
    sensor_found = true;
    Serial.println("✓ Qwiic PIR Found at 0x12!");
    
    // Configure sensor
    Serial.println("\nConfiguring PIR sensor...");
    
    // Set debounce time (1-255, units of 0.5 seconds)
    // 2 = 1 second debounce
    pir.setDebounceTime(2);
    Serial.print("  Debounce time set to: ");
    Serial.print(pir.getDebounceTime());
    Serial.println(" x 0.5s = 1 second");
    
    // Get detection range (fixed by hardware)
    Serial.print("  Detection range: ~1 meter (70° cone)");
    Serial.println();
    
    // Get firmware version
    Serial.print("  Firmware version: ");
    Serial.println(pir.getFirmwareVersion());
    
    // Clear any pending events
    pir.clearEventBits();
    
    Serial.println("\n⚠️  PIR Sensor Warm-up Period");
    Serial.println("Please wait 30 seconds for sensor to stabilize...");
    
    // Warm-up countdown
    for (int i = 30; i > 0; i--) {
      Serial.print(i);
      Serial.print("... ");
      if (i % 10 == 0 || i <= 5) Serial.println();
      delay(1000);
    }
    Serial.println("\n✓ Sensor ready for motion detection!");
  }

  Serial.println("\n=== Sensor Summary ===");
  Serial.print("Qwiic PIR (Motion Detection): ");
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
    Serial.println("\n=== Starting motion monitoring ===");
    Serial.println("System is now actively monitoring for motion...");
    Serial.println("Move in front of the sensor to trigger detection.\n");
    sessionStartTime = millis();
  }
}

void checkMotion() {
  if (!sensor_found) return;
  
  // Check if motion was detected
  if (pir.objectDetected()) {
    unsigned long currentTime = millis();
    
    // Debounce - ignore if too soon after last detection
    if (currentTime - lastMotionTime >= DEBOUNCE_TIME) {
      lastMotionTime = currentTime;
      motionCount++;
      
      // Calculate time since session start
      unsigned long elapsedSeconds = (currentTime - sessionStartTime) / 1000;
      
      Serial.println("\n╔════════════════════════════════════════╗");
      Serial.println("║      🚨 MOTION DETECTED! 🚨           ║");
      Serial.println("╚════════════════════════════════════════╝");
      Serial.print("  Detection #");
      Serial.println(motionCount);
      Serial.print("  Time: ");
      Serial.print(elapsedSeconds);
      Serial.println(" seconds since start");
      Serial.print("  Timestamp: ");
      Serial.print(currentTime / 1000);
      Serial.println(" s");
      
      // Print detection rate
      if (elapsedSeconds > 0) {
        float rate = (float)motionCount / (elapsedSeconds / 60.0);
        Serial.print("  Detection rate: ");
        Serial.print(rate, 2);
        Serial.println(" events/minute");
      }
      Serial.println();
      
      // Clear the event bit
      pir.clearEventBits();
    }
  }
  
  // Check if sensor is available
  if (pir.available()) {
    // Check for events
    if (pir.rawDetected()) {
      Serial.println("  Raw detection event registered");
    }
  }
}

void printStatus() {
  if (!sensor_found) return;
  
  Serial.println("========================================");
  Serial.println("     PIR MOTION SENSOR STATUS");
  Serial.println("========================================");
  
  Serial.println("\n[Qwiic PIR - Motion Detection]");
  
  Serial.print("  📊 Total Detections: ");
  Serial.println(motionCount);
  
  unsigned long elapsedSeconds = (millis() - sessionStartTime) / 1000;
  Serial.print("  ⏱️  Monitoring Time:  ");
  Serial.print(elapsedSeconds / 60);
  Serial.print(" min ");
  Serial.print(elapsedSeconds % 60);
  Serial.println(" sec");
  
  if (lastMotionTime > 0) {
    unsigned long timeSinceMotion = (millis() - lastMotionTime) / 1000;
    Serial.print("  🕐 Last Motion:      ");
    Serial.print(timeSinceMotion);
    Serial.println(" seconds ago");
  } else {
    Serial.println("  🕐 Last Motion:      No motion detected yet");
  }
  
  // Detection rate
  if (elapsedSeconds > 60) {
    float rate = (float)motionCount / (elapsedSeconds / 60.0);
    Serial.print("  📈 Detection Rate:   ");
    Serial.print(rate, 2);
    Serial.println(" events/minute");
  }
  
  // Sensor status
  Serial.print("\n  Status: ");
  if (pir.isObjectDetected()) {
    Serial.println("🔴 MOTION ACTIVE");
  } else {
    Serial.println("🟢 NO MOTION");
  }
  
  Serial.print("  Debounce: ");
  Serial.print(pir.getDebounceTime() * 0.5);
  Serial.println(" seconds");
  
  Serial.println("========================================\n");
}

void printStatistics() {
  if (!sensor_found || motionCount == 0) return;
  
  unsigned long elapsedSeconds = (millis() - sessionStartTime) / 1000;
  
  Serial.println("\n╔════════════════════════════════════════╗");
  Serial.println("║       📊 SESSION STATISTICS 📊         ║");
  Serial.println("╚════════════════════════════════════════╝");
  Serial.print("  Total Detections:    ");
  Serial.println(motionCount);
  Serial.print("  Session Duration:    ");
  Serial.print(elapsedSeconds / 60);
  Serial.print(" minutes, ");
  Serial.print(elapsedSeconds % 60);
  Serial.println(" seconds");
  
  if (elapsedSeconds > 0) {
    float avgRate = (float)motionCount / (elapsedSeconds / 60.0);
    Serial.print("  Average Rate:        ");
    Serial.print(avgRate, 2);
    Serial.println(" detections/min");
    
    float avgInterval = (float)elapsedSeconds / motionCount;
    Serial.print("  Avg Time Between:    ");
    Serial.print(avgInterval, 1);
    Serial.println(" seconds");
  }
  Serial.println();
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
  
  // Check for motion continuously
  checkMotion();
  
  // Print status every 30 seconds
  static unsigned long lastStatusPrint = 0;
  if (millis() - lastStatusPrint >= 30000) {
    lastStatusPrint = millis();
    printStatus();
    
#if ENABLE_WIFI
    checkWiFiStatus();
#endif
  }
  
  // Print statistics every 5 minutes
  static unsigned long lastStatsPrint = 0;
  if (millis() - lastStatsPrint >= 300000) {
    lastStatsPrint = millis();
    printStatistics();
  }
  
  // Small delay to prevent tight loop
  delay(100);
}
