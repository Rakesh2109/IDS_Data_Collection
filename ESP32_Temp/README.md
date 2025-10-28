# ESP32_Temp - Temperature Monitoring Project

Real-time temperature monitoring system using ESP32-S3 Reverse TFT Feather and MCP9808 sensor for IDS data collection.

## 🎯 Project Overview

This project monitors ambient temperature with high accuracy (±0.25°C) and displays real-time data on a color TFT screen. Designed as part of an intrusion detection system for environmental monitoring.

## 🔧 Hardware Requirements

### Main Components
- **ESP32-S3 Reverse TFT Feather** (Adafruit)
- **MCP9808 High Accuracy I2C Temperature Sensor** (Adafruit)
- **STEMMA QT Cable** (4-pin JST SH)
- **USB-C Cable** (for programming and power)

### Display Specifications
- **Screen**: 240x135 ST7789 TFT LCD
- **Connection**: Built-in SPI (GPIO 42, 40, 41)
- **Backlight**: GPIO 45 controlled

### Sensor Specifications
- **Accuracy**: ±0.25°C (typical), ±0.5°C (maximum)
- **Resolution**: 0.0625°C (1/16°C)
- **Range**: -40°C to +125°C
- **Interface**: I2C (STEMMA QT)
- **Address**: 0x18 (default)

## 📋 Pin Configuration

| Component | ESP32-S3 Pin | Function |
|-----------|--------------|----------|
| MCP9808 SDA | GPIO 3 | I2C Data |
| MCP9808 SCL | GPIO 4 | I2C Clock |
| TFT CS | GPIO 42 | SPI Chip Select |
| TFT DC | GPIO 40 | Data/Command |
| TFT RST | GPIO 41 | Reset |
| Backlight | GPIO 45 | Backlight Control |

## 🚀 Quick Start

### 1. Hardware Setup
```
ESP32-S3 Feather ←→ MCP9808
     [STEMMA QT] ←→ [STEMMA QT]
     (4-wire cable)
```

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/ESP32_Temp

# Build and upload
pio run -t upload

# Monitor serial output
pio device monitor
```

### 3. Configuration
Edit `src/main.cpp` to customize:

**WiFi Settings:**
```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

**Feature Toggles:**
```cpp
#define ENABLE_DISPLAY 1  // 1=ON, 0=OFF
#define ENABLE_WIFI 1     // 1=ON, 0=OFF
```

## 📊 Features

### Display Modes
- **Large Temperature**: Shows current reading (e.g., "24.5°C")
- **Color Coding**: Background changes with temperature
  - 🔵 **Blue**: < 15°C (Very Cold)
  - 🔵 **Cyan**: 15-20°C (Cold)
  - 🟢 **Green**: 20-25°C (Comfortable)
  - 🟡 **Yellow**: 25-30°C (Warm)
  - 🔴 **Red**: > 30°C (Hot)
- **Status Text**: Shows temperature range description
- **Temperature Bar**: Visual indicator on right side

### WiFi Connectivity
- **Connection**: Attempts WiFi connection twice at startup
- **No Auto-reconnect**: Prevents constant retry attempts
- **Local Only**: No external data transmission
- **Status Updates**: Reports connection status every 60 seconds

### Error Handling
- **Sensor Errors**: Uses last known good reading
- **Connection Issues**: Graceful degradation
- **Display Fallback**: Shows error count and status

## 💻 Serial Monitor Output

### Normal Operation
```
=== Starting MCP9808 Temperature Monitor ===
I2C initialized on pins SDA:3, SCL:4
Backlight ON (GPIO 45)
Using TFT pins: CS=42, DC=40, RST=41 (board predefined)
Display initialized successfully
🔗 Trying WiFi connection (2 attempts only): Reddy
Attempt 1/2: ..........
✓ WiFi connected!
IP address: 192.168.1.100
--- Reading temperature ---
✓ Temperature: 24.50°C
--- Waiting 5 seconds ---
```

### Error Conditions
```
✗ Sensor error (count: 1) - using last good value
📶 WiFi Status: Disconnected (no auto-reconnect)
```

## 🔧 Troubleshooting

### Display Issues
- **Black screen**: Check backlight connection (GPIO 45)
- **No startup colors**: Verify SPI pin connections
- **Wrong orientation**: Modify `tft.setRotation(3)` value

### Sensor Issues
- **-999.0 readings**: Check STEMMA QT cable connection
- **Intermittent errors**: Verify I2C pull-up resistors
- **Wrong address**: Some boards use 0x19 instead of 0x18

### WiFi Issues
- **Connection fails**: Check network name/password spelling
- **Weak signal**: Move closer to router or use WiFi extender
- **Enterprise networks**: May require additional configuration

### Upload Issues
- **Device not found**: Enter boot mode (BOOT + RESET buttons)
- **Permission denied**: Check USB cable (data cable required)
- **Compilation errors**: Verify all libraries are installed

## 📁 Project Structure

```
ESP32_Temp/
├── platformio.ini          # Project configuration
├── src/
│   └── main.cpp            # Main application code
├── include/                # Custom header files
├── lib/                    # Local libraries
└── README.md               # This file
```

## 📚 Libraries Used

- **Adafruit GFX Library**: Graphics primitives
- **Adafruit ST7735/ST7789**: TFT display driver
- **WiFi**: ESP32 WiFi connectivity
- **Wire**: I2C communication

## 🔄 Update Intervals

- **Temperature Reading**: Every 5 seconds
- **Display Update**: Immediate (with each reading)
- **WiFi Status Check**: Every 60 seconds
- **Serial Output**: Every 5 seconds

## 🎛️ Customization Options

### Temperature Thresholds
Modify color zones in `displayTemperature()`:
```cpp
if (temp < 15.0) {          // Very Cold threshold
if (temp < 20.0) {          // Cold threshold  
if (temp < 25.0) {          // Comfortable threshold
if (temp < 30.0) {          // Warm threshold
// else = Hot
```

### Update Frequency
Change reading interval in `loop()`:
```cpp
delay(5000);  // 5 seconds (5000ms)
```

### I2C Speed
Adjust I2C clock in `setup()`:
```cpp
Wire.setClock(100000);  // 100kHz (standard)
Wire.setClock(400000);  // 400kHz (fast mode)
```

## 📈 Performance

- **Accuracy**: ±0.25°C typical
- **Resolution**: 0.0625°C (16 steps per degree)
- **Response Time**: < 250ms typical
- **Power Consumption**: ~80mA (display on), ~20mA (display off)
- **WiFi Range**: 50-100m typical (depending on environment)

## 🔐 Security Considerations

- **Local Processing**: All data processed on-device
- **No Cloud**: No automatic external data transmission
- **WiFi**: Uses WPA2/WPA3 encryption
- **Access Control**: Physical device access required for configuration

## 📝 Version History

- **v1.0.0**: Initial release with display and WiFi support
- **v1.1.0**: Added limited retry WiFi connection
- **v1.2.0**: Improved error handling and status reporting

## 🤝 Contributing

To contribute to this project:
1. Test changes on actual hardware
2. Follow existing code style
3. Update documentation for any new features
4. Ensure serial output remains informative

## 📄 License

Part of the IDS Data Collection repository. See main repository for licensing information.
