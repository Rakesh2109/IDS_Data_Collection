#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_LSM9DS1.h>
#include <Adafruit_Sensor.h>

// Enable/Disable features (set to 0 to disable)
#define ENABLE_DISPLAY 1
#define ENABLE_WIFI 1

// Enable/Disable individual sensors
#define ENABLE_MCP9808 1
#define ENABLE_MPU6050 1
#define ENABLE_LSM9DS1 1

// Function declarations
float readMCP9808();
void readMPU6050();
void readLSM9DS1();
void connectWiFi();
void checkWiFiStatus();
#if ENABLE_DISPLAY
void displayAllSensors();
#endif

#if ENABLE_DISPLAY
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

// TFT Display pins - Use board's predefined pins
// TFT_CS = 42, TFT_RST = 41, TFT_DC = 40 (predefined in board variant)
#define TFT_BACKLIGHT  45  // Backlight
#endif

// I2C Configuration for STEMMA QT
#define I2C_SDA        3   // GPIO 3 (Blue wire)
#define I2C_SCL        4   // GPIO 4 (Yellow wire)

// MCP9808 Configuration
#define MCP9808_ADDR   0x18  // Default I2C address
#define MCP9808_TEMP_REG 0x05  // Temperature register

// Sensor Objects
Adafruit_MPU6050 mpu;
Adafruit_LSM9DS1 lsm = Adafruit_LSM9DS1();

// Sensor status flags
bool mcp9808_found = false;
bool mpu6050_found = false;
bool lsm9ds1_found = false;

// Sensor data storage
struct SensorData {
  // MCP9808
  float temperature = 0.0;
  
  // MPU6050
  float mpu_accel_x = 0.0, mpu_accel_y = 0.0, mpu_accel_z = 0.0;
  float mpu_gyro_x = 0.0, mpu_gyro_y = 0.0, mpu_gyro_z = 0.0;
  float mpu_temp = 0.0;
  
  // LSM9DS1
  float lsm_accel_x = 0.0, lsm_accel_y = 0.0, lsm_accel_z = 0.0;
  float lsm_mag_x = 0.0, lsm_mag_y = 0.0, lsm_mag_z = 0.0;
  float lsm_gyro_x = 0.0, lsm_gyro_y = 0.0, lsm_gyro_z = 0.0;
  float lsm_temp = 0.0;
  float heading = 0.0;
} sensorData;

#if ENABLE_WIFI
// WiFi Configuration - Just for connection, no data sending
const char* ssid = "Reddy";         // Your WiFi network name
const char* password = "12345678";   // Your WiFi password
#endif

#if ENABLE_DISPLAY
// Display object - use board's predefined pins and hardware SPI
static Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// Color definitions (16-bit RGB565)
#define BLACK    0x0000
#define BLUE     0x001F
#define RED      0xF800
#define GREEN    0x07E0
#define CYAN     0x07FF
#define MAGENTA  0xF81F
#define YELLOW   0xFFE0
#define WHITE    0xFFFF
#define ORANGE   0xFD20
#define GRAY     0x8410
#endif

void setup() {
  Serial.begin(115200);
  delay(2000);  // Give more time for startup
  Serial.println("=== Starting Multi-Sensor System ===");
  Serial.println("ESP32 -> Qwiic/STEMMA QT Hub -> Multiple Sensors");
  Serial.println();

  // Initialize I2C with error checking
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);  // Set I2C to 400kHz
  Serial.println("I2C initialized on pins SDA:3, SCL:4");
  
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

#if ENABLE_MCP9808
  // Initialize MCP9808 Temperature Sensor
  Serial.println("Initializing MCP9808 Temperature Sensor...");
  Wire.beginTransmission(MCP9808_ADDR);
  if (Wire.endTransmission() == 0) {
    mcp9808_found = true;
    Serial.println("✓ MCP9808 Found at 0x18!");
  } else {
    Serial.println("✗ MCP9808 NOT found");
  }
#endif

#if ENABLE_MPU6050
  // Initialize MPU6050
  Serial.println("\nInitializing MPU6050 6-Axis IMU...");
  if (mpu.begin(0x68, &Wire)) {
    mpu6050_found = true;
    Serial.println("✓ MPU6050 Found at 0x68!");
    
    // Configure MPU6050
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    Serial.println("  Config: ±8G accel, ±500dps gyro, 21Hz filter");
  } else {
    Serial.println("✗ MPU6050 NOT found");
  }
#endif

#if ENABLE_LSM9DS1
  // Initialize LSM9DS1
  Serial.println("\nInitializing LSM9DS1 9-Axis IMU...");
  if (lsm.begin()) {
    lsm9ds1_found = true;
    Serial.println("✓ LSM9DS1 Found at 0x6B/0x1E!");
    
    // Configure LSM9DS1
    lsm.setupAccel(lsm.LSM9DS1_ACCELRANGE_2G);
    lsm.setupMag(lsm.LSM9DS1_MAGGAIN_4GAUSS);
    lsm.setupGyro(lsm.LSM9DS1_GYROSCALE_245DPS);
    Serial.println("  Config: ±2G accel, ±4gauss mag, ±245dps gyro");
  } else {
    Serial.println("✗ LSM9DS1 NOT found");
  }
#endif

  Serial.println("\n=== Sensor Summary ===");
  Serial.print("MCP9808 (Temp):  ");
  Serial.println(mcp9808_found ? "ACTIVE" : "INACTIVE");
  Serial.print("MPU6050 (6-DoF): ");
  Serial.println(mpu6050_found ? "ACTIVE" : "INACTIVE");
  Serial.print("LSM9DS1 (9-DoF): ");
  Serial.println(lsm9ds1_found ? "ACTIVE" : "INACTIVE");
  Serial.println();

#if ENABLE_DISPLAY
  // Turn on backlight first
  pinMode(TFT_BACKLIGHT, OUTPUT);
  digitalWrite(TFT_BACKLIGHT, HIGH);
  Serial.println("Backlight ON (GPIO 45)");
  
  // Initialize display with delay
  delay(100);
  Serial.println("Using TFT pins: CS=42, DC=40, RST=41 (board predefined)");
  tft.init(135, 240);  // Initialize ST7789 240x135 display
  delay(100);
  
  // Set rotation 
  tft.setRotation(3);  // Landscape mode
  Serial.println("Display rotation set");
  
  // Clear display with test pattern
  tft.fillScreen(RED);
  delay(300);
  tft.fillScreen(GREEN); 
  delay(300);
  tft.fillScreen(BLUE);
  delay(300);
  tft.fillScreen(BLACK);
  
  // Show startup message
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 20);
  tft.printf("Multi-Sensor");
  tft.setCursor(10, 45);
  tft.printf("System");
  
  tft.setTextSize(1);
  tft.setCursor(10, 75);
  tft.setTextColor(mcp9808_found ? GREEN : RED);
  tft.printf("MCP9808: %s", mcp9808_found ? "OK" : "FAIL");
  
  tft.setCursor(10, 90);
  tft.setTextColor(mpu6050_found ? GREEN : RED);
  tft.printf("MPU6050: %s", mpu6050_found ? "OK" : "FAIL");
  
  tft.setCursor(10, 105);
  tft.setTextColor(lsm9ds1_found ? GREEN : RED);
  tft.printf("LSM9DS1: %s", lsm9ds1_found ? "OK" : "FAIL");
  
  Serial.println("Display initialized successfully");
  delay(3000);
#else
  Serial.println("Display disabled (ENABLE_DISPLAY = 0)");
#endif

#if ENABLE_WIFI
  // Initialize WiFi
  connectWiFi();
#else
  Serial.println("WiFi disabled (ENABLE_WIFI = 0)");
#endif

  Serial.println("\n=== Starting continuous monitoring ===\n");
}

float readMCP9808() {
  if (!mcp9808_found) return -999.0;
  
  Wire.beginTransmission(MCP9808_ADDR);
  Wire.write(MCP9808_TEMP_REG);
  if (Wire.endTransmission() != 0) {
    return -999.0;
  }
  
  Wire.requestFrom(MCP9808_ADDR, 2);
  if (Wire.available() != 2) {
    return -999.0;
  }
  
  uint8_t msb = Wire.read();
  uint8_t lsb = Wire.read();
  
  // Convert to temperature
  uint16_t rawTemp = ((msb & 0x1F) << 8) | lsb;
  if (msb & 0x10) {
    rawTemp -= 4096;  // Negative temperature
  }
  
  float temperature = rawTemp * 0.0625;  // Convert to Celsius
  return temperature;
}

void readMPU6050() {
  if (!mpu6050_found) return;
  
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  
  sensorData.mpu_accel_x = a.acceleration.x;
  sensorData.mpu_accel_y = a.acceleration.y;
  sensorData.mpu_accel_z = a.acceleration.z;
  
  sensorData.mpu_gyro_x = g.gyro.x;
  sensorData.mpu_gyro_y = g.gyro.y;
  sensorData.mpu_gyro_z = g.gyro.z;
  
  sensorData.mpu_temp = temp.temperature;
}

void readLSM9DS1() {
  if (!lsm9ds1_found) return;
  
  lsm.read();
  sensors_event_t accel, mag, gyro, temp;
  lsm.getEvent(&accel, &mag, &gyro, &temp);
  
  sensorData.lsm_accel_x = accel.acceleration.x;
  sensorData.lsm_accel_y = accel.acceleration.y;
  sensorData.lsm_accel_z = accel.acceleration.z;
  
  sensorData.lsm_mag_x = mag.magnetic.x;
  sensorData.lsm_mag_y = mag.magnetic.y;
  sensorData.lsm_mag_z = mag.magnetic.z;
  
  sensorData.lsm_gyro_x = gyro.gyro.x;
  sensorData.lsm_gyro_y = gyro.gyro.y;
  sensorData.lsm_gyro_z = gyro.gyro.z;
  
  sensorData.lsm_temp = temp.temperature;
  
  // Calculate heading (compass direction)
  float heading = (atan2(mag.magnetic.y, mag.magnetic.x) * 180) / PI;
  if (heading < 0) {
    heading += 360;
  }
  sensorData.heading = heading;
}

#if ENABLE_DISPLAY
void displayAllSensors() {
  tft.fillScreen(BLACK);
  tft.setTextSize(1);
  
  int y = 2;
  
  // MCP9808 Temperature
  if (mcp9808_found) {
    tft.setTextColor(CYAN);
    tft.setCursor(2, y);
    tft.printf("TEMP: %.2fC", sensorData.temperature);
    y += 10;
  }
  
  // MPU6050 Data
  if (mpu6050_found) {
    tft.setTextColor(GREEN);
    tft.setCursor(2, y);
    tft.printf("MPU6050 (6-axis)");
    y += 10;
    
    tft.setTextColor(WHITE);
    tft.setCursor(2, y);
    tft.printf("A:%.1f,%.1f,%.1f", 
               sensorData.mpu_accel_x, 
               sensorData.mpu_accel_y, 
               sensorData.mpu_accel_z);
    y += 10;
    
    tft.setCursor(2, y);
    tft.printf("G:%.1f,%.1f,%.1f", 
               sensorData.mpu_gyro_x, 
               sensorData.mpu_gyro_y, 
               sensorData.mpu_gyro_z);
    y += 10;
  }
  
  // LSM9DS1 Data
  if (lsm9ds1_found) {
    tft.setTextColor(YELLOW);
    tft.setCursor(2, y);
    tft.printf("LSM9DS1 (9-axis)");
    y += 10;
    
    tft.setTextColor(WHITE);
    tft.setCursor(2, y);
    tft.printf("A:%.1f,%.1f,%.1f", 
               sensorData.lsm_accel_x, 
               sensorData.lsm_accel_y, 
               sensorData.lsm_accel_z);
    y += 10;
    
    tft.setCursor(2, y);
    tft.printf("M:%.1f,%.1f,%.1f", 
               sensorData.lsm_mag_x, 
               sensorData.lsm_mag_y, 
               sensorData.lsm_mag_z);
    y += 10;
    
    tft.setCursor(2, y);
    tft.printf("G:%.1f,%.1f,%.1f", 
               sensorData.lsm_gyro_x, 
               sensorData.lsm_gyro_y, 
               sensorData.lsm_gyro_z);
    y += 10;
    
    // Heading
    tft.setTextColor(MAGENTA);
    tft.setCursor(2, y);
    tft.printf("HEAD: %.0fdeg", sensorData.heading);
    y += 10;
  }
  
  // Draw compass if LSM9DS1 is active
  if (lsm9ds1_found) {
    int centerX = 210;
    int centerY = 67;
    int radius = 25;
    
    // Draw compass circle
    tft.drawCircle(centerX, centerY, radius, MAGENTA);
    
    // Draw N marker
    tft.setCursor(centerX-3, centerY-radius-8);
    tft.setTextColor(RED);
    tft.printf("N");
    
    // Draw needle pointing to heading
    float radians = (sensorData.heading - 90) * PI / 180.0;
    int needleX = centerX + (radius - 5) * cos(radians);
    int needleY = centerY + (radius - 5) * sin(radians);
    
    tft.drawLine(centerX, centerY, needleX, needleY, YELLOW);
    tft.fillCircle(centerX, centerY, 3, YELLOW);
  }
}
#endif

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
  
  if (currentTime - lastRead >= 2000) {  // Read every 2 seconds
    lastRead = currentTime;
    
    Serial.println("========================================");
    Serial.println("          MULTI-SENSOR READING");
    Serial.println("========================================");
    
    // Read MCP9808
#if ENABLE_MCP9808
    if (mcp9808_found) {
      sensorData.temperature = readMCP9808();
      Serial.println("\n[MCP9808 - Temperature Sensor]");
      Serial.print("  Temperature: ");
      Serial.print(sensorData.temperature, 2);
      Serial.println(" °C");
    }
#endif
    
    // Read MPU6050
#if ENABLE_MPU6050
    if (mpu6050_found) {
      readMPU6050();
      Serial.println("\n[MPU6050 - 6-Axis IMU]");
      Serial.print("  Accel (m/s²): X=");
      Serial.print(sensorData.mpu_accel_x, 2);
      Serial.print(" Y=");
      Serial.print(sensorData.mpu_accel_y, 2);
      Serial.print(" Z=");
      Serial.println(sensorData.mpu_accel_z, 2);
      
      Serial.print("  Gyro (rad/s): X=");
      Serial.print(sensorData.mpu_gyro_x, 2);
      Serial.print(" Y=");
      Serial.print(sensorData.mpu_gyro_y, 2);
      Serial.print(" Z=");
      Serial.println(sensorData.mpu_gyro_z, 2);
      
      Serial.print("  Temperature: ");
      Serial.print(sensorData.mpu_temp, 1);
      Serial.println(" °C");
    }
#endif
    
    // Read LSM9DS1
#if ENABLE_LSM9DS1
    if (lsm9ds1_found) {
      readLSM9DS1();
      Serial.println("\n[LSM9DS1 - 9-Axis IMU]");
      Serial.print("  Accel (m/s²): X=");
      Serial.print(sensorData.lsm_accel_x, 2);
      Serial.print(" Y=");
      Serial.print(sensorData.lsm_accel_y, 2);
      Serial.print(" Z=");
      Serial.println(sensorData.lsm_accel_z, 2);
      
      Serial.print("  Mag (gauss):  X=");
      Serial.print(sensorData.lsm_mag_x, 2);
      Serial.print(" Y=");
      Serial.print(sensorData.lsm_mag_y, 2);
      Serial.print(" Z=");
      Serial.println(sensorData.lsm_mag_z, 2);
      
      Serial.print("  Gyro (dps):   X=");
      Serial.print(sensorData.lsm_gyro_x, 2);
      Serial.print(" Y=");
      Serial.print(sensorData.lsm_gyro_y, 2);
      Serial.print(" Z=");
      Serial.println(sensorData.lsm_gyro_z, 2);
      
      Serial.print("  Heading: ");
      Serial.print(sensorData.heading, 1);
      Serial.println(" degrees");
      
      Serial.print("  Temperature: ");
      Serial.print(sensorData.lsm_temp, 1);
      Serial.println(" °C");
    }
#endif
    
#if ENABLE_DISPLAY
    displayAllSensors();
#endif

#if ENABLE_WIFI
    checkWiFiStatus();
#endif
    
    Serial.println("========================================\n");
  }
}
