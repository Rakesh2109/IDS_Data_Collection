#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
// No HTTPClient needed - we're not sending data

// Enable/Disable features (set to 0 to disable)
#define ENABLE_DISPLAY 1
#define ENABLE_WIFI 1

// Function declarations
float readMCP9808();
void connectWiFi();
void checkWiFiStatus();
#if ENABLE_DISPLAY
void displayTemperature(float temp);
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


#if ENABLE_WIFI
// WiFi Configuration - Just for connection, no data sending
const char* ssid = "Reddy";         // Your WiFi network name
const char* password = "12345678";   // Your WiFi password
// No server URL needed - we're not sending data anywhere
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
  Serial.println("=== Starting MCP9808 Temperature Monitor ===");

  // Initialize I2C with error checking
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(100000);  // Set I2C to 100kHz
  Serial.println("I2C initialized on pins SDA:3, SCL:4");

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
  
  // Show startup message using printf
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 30);
  tft.printf("Temp Monitor");
  tft.setCursor(10, 60);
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

float readMCP9808() {
  Wire.beginTransmission(MCP9808_ADDR);
  Wire.write(MCP9808_TEMP_REG);
  if (Wire.endTransmission() != 0) {
    Serial.println("Failed to write to MCP9808");
    return -999.0;
  }
  
  Wire.requestFrom(MCP9808_ADDR, 2);
  if (Wire.available() != 2) {
    Serial.println("Failed to read from MCP9808");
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

#if ENABLE_DISPLAY
void displayTemperature(float temp) {
  // Choose colors based on temperature
  uint16_t bgColor, textColor;
  
  if (temp < 15.0) {
    bgColor = BLUE;
    textColor = WHITE;
  } else if (temp < 20.0) {
    bgColor = CYAN;
    textColor = BLACK;
  } else if (temp < 25.0) {
    bgColor = GREEN;
    textColor = BLACK;
  } else if (temp < 30.0) {
    bgColor = YELLOW;
    textColor = BLACK;
  } else {
    bgColor = RED;
    textColor = WHITE;
  }
  
  // Clear screen with background color
  tft.fillScreen(bgColor);
  
  // Display temperature using printf formatting
  tft.setTextColor(textColor);
  tft.setTextSize(3);
  tft.setCursor(20, 30);
  tft.printf("%.1f°C", temp);
  
  // Display temperature range indicator using printf
  tft.setTextSize(2);
  tft.setCursor(20, 80);
  
  const char* tempRange;
  if (temp < 15.0) {
    tempRange = "VERY COLD";
  } else if (temp < 20.0) {
    tempRange = "COLD";
  } else if (temp < 25.0) {
    tempRange = "COMFORTABLE";
  } else if (temp < 30.0) {
    tempRange = "WARM";
  } else {
    tempRange = "HOT";
  }
  
  tft.printf("%s", tempRange);
  
  // Draw temperature bars
  int barHeight = (int)((temp + 10) * 2);  // Scale temperature to bar height
  if (barHeight > 120) barHeight = 120;
  if (barHeight < 0) barHeight = 0;
  
  tft.fillRect(200, 135 - barHeight, 30, barHeight, textColor);
}
#endif

#if ENABLE_WIFI
// WiFi event handler removed - no auto-reconnection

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

// Data sending function removed - we're only connecting to WiFi, not sending data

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
  static int errorCount = 0;
  static float lastGoodTemp = 22.5;
  
  Serial.println("--- Reading temperature ---");
  
  float temperature = readMCP9808();
  
  if (temperature != -999.0) {
    Serial.print("✓ Temperature: ");
    Serial.print(temperature, 2);
    Serial.println("°C");
    
    lastGoodTemp = temperature;
    errorCount = 0;
    
#if ENABLE_DISPLAY
    displayTemperature(temperature);
#endif

#if ENABLE_WIFI
    // Just check WiFi connection status (no data sending)
    checkWiFiStatus();
#endif
  } else {
    errorCount++;
    Serial.print("✗ Sensor error (count: ");
    Serial.print(errorCount);
    Serial.println(") - using last good value");
    
#if ENABLE_DISPLAY
    displayTemperature(lastGoodTemp);
#endif
  }
  
  Serial.println("--- Waiting 5 seconds ---");
  delay(5000);  // Update every 5 seconds
}
