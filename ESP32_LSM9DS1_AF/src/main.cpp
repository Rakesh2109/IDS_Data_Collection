#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_LSM9DS1.h>
#include <Adafruit_Sensor.h>

// Enable/Disable features (set to 0 to disable)
#define ENABLE_DISPLAY 1
#define ENABLE_WIFI 1

// Function declarations
void readLSM9DS1();
void connectWiFi();
void checkWiFiStatus();
#if ENABLE_DISPLAY
void displaySensorData(sensors_event_t &accel, sensors_event_t &mag, sensors_event_t &gyro, sensors_event_t &temp);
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

// LSM9DS1 Object
Adafruit_LSM9DS1 lsm = Adafruit_LSM9DS1();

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
#endif

void setupSensor() {
  Serial.println("Looking for LSM9DS1...");
  
  // Try to initialize!
  if (!lsm.begin()) {
    Serial.println("Failed to find LSM9DS1 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("LSM9DS1 Found!");

  // Setup accelerometer range (2, 4, 8, or 16 G)
  lsm.setupAccel(lsm.LSM9DS1_ACCELRANGE_2G);
  Serial.println("Accelerometer range set to: ±2G");

  // Setup magnetometer gain (4, 8, 12, or 16 gauss)
  lsm.setupMag(lsm.LSM9DS1_MAGGAIN_4GAUSS);
  Serial.println("Magnetometer gain set to: ±4 gauss");

  // Setup gyroscope range (245, 500, or 2000 dps)
  lsm.setupGyro(lsm.LSM9DS1_GYROSCALE_245DPS);
  Serial.println("Gyroscope range set to: ±245 dps");
}

void setup() {
  Serial.begin(115200);
  delay(2000);  // Give more time for startup
  Serial.println("=== Starting LSM9DS1 9-Axis Motion Monitor ===");

  // Initialize I2C with error checking
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);  // Set I2C to 400kHz
  Serial.println("I2C initialized on pins SDA:3, SCL:4");

  // Initialize LSM9DS1
  setupSensor();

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
  delay(500);
  tft.fillScreen(GREEN); 
  delay(500);
  tft.fillScreen(BLUE);
  delay(500);
  tft.fillScreen(BLACK);
  
  // Show startup message
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 20);
  tft.printf("LSM9DS1");
  tft.setCursor(10, 45);
  tft.printf("9-Axis");
  tft.setCursor(10, 70);
  tft.printf("Monitor");
  tft.setCursor(10, 95);
  tft.printf("Starting...");
  
  Serial.println("Display initialized successfully");
  delay(2000);
#else
  Serial.println("Display disabled (ENABLE_DISPLAY = 0)");
#endif

#if ENABLE_WIFI
  // Initialize WiFi
  connectWiFi();
#else
  Serial.println("WiFi disabled (ENABLE_WIFI = 0)");
#endif
}

void readLSM9DS1() {
  lsm.read();  // Read all sensor data
  
  sensors_event_t accel, mag, gyro, temp;
  lsm.getEvent(&accel, &mag, &gyro, &temp);

  Serial.println("--- LSM9DS1 9-Axis Data ---");
  
  // Acceleration
  Serial.print("Accel X: ");
  Serial.print(accel.acceleration.x, 2);
  Serial.print(" Y: ");
  Serial.print(accel.acceleration.y, 2);
  Serial.print(" Z: ");
  Serial.print(accel.acceleration.z, 2);
  Serial.println(" m/s^2");

  // Magnetometer
  Serial.print("Mag   X: ");
  Serial.print(mag.magnetic.x, 2);
  Serial.print(" Y: ");
  Serial.print(mag.magnetic.y, 2);
  Serial.print(" Z: ");
  Serial.print(mag.magnetic.z, 2);
  Serial.println(" gauss");

  // Gyroscope
  Serial.print("Gyro  X: ");
  Serial.print(gyro.gyro.x, 2);
  Serial.print(" Y: ");
  Serial.print(gyro.gyro.y, 2);
  Serial.print(" Z: ");
  Serial.print(gyro.gyro.z, 2);
  Serial.println(" dps");

  // Temperature
  Serial.print("Temp: ");
  Serial.print(temp.temperature, 1);
  Serial.println(" C");

  // Calculate heading (compass direction)
  float heading = (atan2(mag.magnetic.y, mag.magnetic.x) * 180) / PI;
  if (heading < 0) {
    heading += 360;
  }
  Serial.print("Heading: ");
  Serial.print(heading, 1);
  Serial.println(" degrees");

#if ENABLE_DISPLAY
  displaySensorData(accel, mag, gyro, temp);
#endif
}

#if ENABLE_DISPLAY
void displaySensorData(sensors_event_t &accel, sensors_event_t &mag, sensors_event_t &gyro, sensors_event_t &temp) {
  // Calculate motion magnitude
  float accelMag = sqrt(accel.acceleration.x * accel.acceleration.x + 
                        accel.acceleration.y * accel.acceleration.y + 
                        accel.acceleration.z * accel.acceleration.z);
  
  // Calculate heading (compass direction)
  float heading = (atan2(mag.magnetic.y, mag.magnetic.x) * 180) / PI;
  if (heading < 0) {
    heading += 360;
  }
  
  // Choose colors based on motion
  uint16_t bgColor, textColor;
  
  if (accelMag < 10.0) {
    bgColor = BLUE;
    textColor = WHITE;
  } else if (accelMag < 12.0) {
    bgColor = GREEN;
    textColor = BLACK;
  } else if (accelMag < 15.0) {
    bgColor = YELLOW;
    textColor = BLACK;
  } else {
    bgColor = RED;
    textColor = WHITE;
  }
  
  // Clear screen with background color
  tft.fillScreen(bgColor);
  
  // Display data in compact format
  tft.setTextColor(textColor);
  tft.setTextSize(1);
  
  // Acceleration
  tft.setCursor(5, 5);
  tft.printf("Accel(m/s2)");
  tft.setCursor(5, 15);
  tft.printf("X:%.1f Y:%.1f", accel.acceleration.x, accel.acceleration.y);
  tft.setCursor(5, 25);
  tft.printf("Z:%.1f", accel.acceleration.z);
  
  // Magnetometer + Heading
  tft.setCursor(5, 40);
  tft.printf("Mag(gauss)");
  tft.setCursor(5, 50);
  tft.printf("X:%.1f Y:%.1f", mag.magnetic.x, mag.magnetic.y);
  tft.setCursor(5, 60);
  tft.printf("Z:%.1f", mag.magnetic.z);
  
  // Heading (compass)
  tft.setTextSize(2);
  tft.setCursor(5, 75);
  tft.printf("%.0f", heading);
  tft.setTextSize(1);
  tft.printf("deg");
  
  // Gyroscope
  tft.setCursor(5, 95);
  tft.printf("Gyro(dps)");
  tft.setCursor(5, 105);
  tft.printf("X:%.1f Y:%.1f", gyro.gyro.x, gyro.gyro.y);
  tft.setCursor(5, 115);
  tft.printf("Z:%.1f", gyro.gyro.z);
  
  // Temperature
  tft.setCursor(5, 125);
  tft.printf("Temp:%.1fC", temp.temperature);
  
  // Draw compass needle visualization
  int centerX = 200;
  int centerY = 67;
  int radius = 30;
  
  // Draw compass circle
  tft.drawCircle(centerX, centerY, radius, textColor);
  tft.drawCircle(centerX, centerY, radius-1, textColor);
  
  // Draw N marker
  tft.setCursor(centerX-3, centerY-radius-10);
  tft.printf("N");
  
  // Draw needle pointing to heading
  float radians = (heading - 90) * PI / 180.0;
  int needleX = centerX + (radius - 5) * cos(radians);
  int needleY = centerY + (radius - 5) * sin(radians);
  
  tft.drawLine(centerX, centerY, needleX, needleY, textColor);
  tft.fillCircle(centerX, centerY, 3, textColor);
}
#endif

#if ENABLE_WIFI
void connectWiFi() {
  // Set WiFi mode but NO auto-reconnect
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(false);  // Disable auto-reconnect
  WiFi.persistent(false);
  
  Serial.print("🔗 Trying WiFi connection (2 attempts only): ");
  Serial.println(ssid);
  
  // Try only 2 times
  for (int try_count = 1; try_count <= 2; try_count++) {
    Serial.print("Attempt ");
    Serial.print(try_count);
    Serial.print("/2: ");
    
    WiFi.begin(ssid, password);
    
    // Wait for connection (shorter timeout per attempt)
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
      return;  // Success - exit function
    } else {
      Serial.println(" Failed");
      WiFi.disconnect();
      delay(1000);  // Wait before next attempt
    }
  }
  
  Serial.println("✗ WiFi connection failed after 2 attempts - giving up");
}

void checkWiFiStatus() {
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck > 60000) { // Check every 60 seconds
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
  Serial.println("--- Reading LSM9DS1 ---");
  
  readLSM9DS1();
  
#if ENABLE_WIFI
  // Just check WiFi connection status (no data sending)
  checkWiFiStatus();
#endif
  
  Serial.println("--- Waiting 2 seconds ---");
  delay(2000);  // Update every 2 seconds
}
