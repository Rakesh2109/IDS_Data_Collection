#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Enable/Disable features (set to 0 to disable)
#define ENABLE_DISPLAY 1
#define ENABLE_WIFI 1

// Function declarations
void readMPU6050();
void connectWiFi();
void checkWiFiStatus();
#if ENABLE_DISPLAY
void displayMotionData(sensors_event_t &a, sensors_event_t &g, sensors_event_t &temp);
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

// MPU6050 Object
Adafruit_MPU6050 mpu;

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

void setup() {
  Serial.begin(115200);
  delay(2000);  // Give more time for startup
  Serial.println("=== Starting MPU6050 Motion Monitor ===");

  // Initialize I2C with error checking
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);  // Set I2C to 400kHz (MPU6050 supports fast mode)
  Serial.println("I2C initialized on pins SDA:3, SCL:4");

  // Initialize MPU6050
  if (!mpu.begin(0x68, &Wire)) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  // Configure MPU6050
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  Serial.print("Accelerometer range set to: ");
  switch (mpu.getAccelerometerRange()) {
  case MPU6050_RANGE_2_G:
    Serial.println("+-2G");
    break;
  case MPU6050_RANGE_4_G:
    Serial.println("+-4G");
    break;
  case MPU6050_RANGE_8_G:
    Serial.println("+-8G");
    break;
  case MPU6050_RANGE_16_G:
    Serial.println("+-16G");
    break;
  }

  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  Serial.print("Gyro range set to: ");
  switch (mpu.getGyroRange()) {
  case MPU6050_RANGE_250_DEG:
    Serial.println("+- 250 deg/s");
    break;
  case MPU6050_RANGE_500_DEG:
    Serial.println("+- 500 deg/s");
    break;
  case MPU6050_RANGE_1000_DEG:
    Serial.println("+- 1000 deg/s");
    break;
  case MPU6050_RANGE_2000_DEG:
    Serial.println("+- 2000 deg/s");
    break;
  }

  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.print("Filter bandwidth set to: ");
  switch (mpu.getFilterBandwidth()) {
  case MPU6050_BAND_260_HZ:
    Serial.println("260 Hz");
    break;
  case MPU6050_BAND_184_HZ:
    Serial.println("184 Hz");
    break;
  case MPU6050_BAND_94_HZ:
    Serial.println("94 Hz");
    break;
  case MPU6050_BAND_44_HZ:
    Serial.println("44 Hz");
    break;
  case MPU6050_BAND_21_HZ:
    Serial.println("21 Hz");
    break;
  case MPU6050_BAND_10_HZ:
    Serial.println("10 Hz");
    break;
  case MPU6050_BAND_5_HZ:
    Serial.println("5 Hz");
    break;
  }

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
  tft.setCursor(10, 30);
  tft.printf("MPU6050");
  tft.setCursor(10, 60);
  tft.printf("Motion Mon");
  tft.setCursor(10, 90);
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

void readMPU6050() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  Serial.println("--- MPU6050 Data ---");
  Serial.print("Acceleration X: ");
  Serial.print(a.acceleration.x);
  Serial.print(", Y: ");
  Serial.print(a.acceleration.y);
  Serial.print(", Z: ");
  Serial.print(a.acceleration.z);
  Serial.println(" m/s^2");

  Serial.print("Rotation X: ");
  Serial.print(g.gyro.x);
  Serial.print(", Y: ");
  Serial.print(g.gyro.y);
  Serial.print(", Z: ");
  Serial.print(g.gyro.z);
  Serial.println(" rad/s");

  Serial.print("Temperature: ");
  Serial.print(temp.temperature);
  Serial.println(" degC");

#if ENABLE_DISPLAY
  displayMotionData(a, g, temp);
#endif
}

#if ENABLE_DISPLAY
void displayMotionData(sensors_event_t &a, sensors_event_t &g, sensors_event_t &temp) {
  // Calculate motion magnitude
  float accelMag = sqrt(a.acceleration.x * a.acceleration.x + 
                        a.acceleration.y * a.acceleration.y + 
                        a.acceleration.z * a.acceleration.z);
  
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
  
  // Display acceleration data
  tft.setTextColor(textColor);
  tft.setTextSize(1);
  tft.setCursor(5, 5);
  tft.printf("Accel (m/s^2)");
  
  tft.setTextSize(2);
  tft.setCursor(5, 20);
  tft.printf("X:%.1f", a.acceleration.x);
  tft.setCursor(5, 40);
  tft.printf("Y:%.1f", a.acceleration.y);
  tft.setCursor(5, 60);
  tft.printf("Z:%.1f", a.acceleration.z);
  
  // Display gyro data
  tft.setTextSize(1);
  tft.setCursor(5, 85);
  tft.printf("Gyro (rad/s)");
  
  tft.setCursor(5, 95);
  tft.printf("X:%.2f Y:%.2f", g.gyro.x, g.gyro.y);
  tft.setCursor(5, 105);
  tft.printf("Z:%.2f", g.gyro.z);
  
  // Display temperature
  tft.setCursor(5, 120);
  tft.printf("Temp: %.1fC", temp.temperature);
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
  Serial.println("--- Reading MPU6050 ---");
  
  readMPU6050();
  
#if ENABLE_WIFI
  // Just check WiFi connection status (no data sending)
  checkWiFiStatus();
#endif
  
  Serial.println("--- Waiting 2 seconds ---");
  delay(2000);  // Update every 2 seconds
}
