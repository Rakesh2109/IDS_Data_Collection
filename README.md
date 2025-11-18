# IDS Data Collection Setup

A comprehensive collection of sensor projects for Intrusion Detection System (IDS) data gathering using ESP32 and various sensors.

## 🎯 Project Overview

This repository contains multiple sensor-based projects designed to collect environmental, motion, proximity, and air quality data for intrusion detection systems. Each project is self-contained with its own code, documentation, and configuration. Projects support both Adafruit and SparkFun sensors with Qwiic/STEMMA QT connectivity.

## 📁 Repository Structure

```
IDS_Data_Collection/
├── README.md                          # This file
├── ESP32_Temp/                        # Temperature monitoring (Adafruit MCP9808)
├── ESP32_MCP9808_AF/                  # Temperature monitoring (Adafruit MCP9808)
├── ESP32_MPU6050/                     # 6-axis motion detection
├── ESP32_LSM9DS1_AF/                  # 9-axis motion + compass
├── ESP32_MultiSensor_AF/              # Combined Adafruit sensors
├── ESP32_SEN_15219/                   # SparkFun environmental (CCS811 + BME280)
├── ESP32_SEN_15335/                   # SparkFun PIR motion detection
├── ESP32_SEN_18345/                   # SparkFun proximity + light
├── ESP32_MultiSensor_SFTP/            # Combined SparkFun sensors
└── docs/                              # Shared documentation
    ├── hardware_guide.md              # Hardware setup guides
    ├── wifi_setup.md                  # WiFi configuration
    └── troubleshooting.md             # Common issues & solutions
```

## 🔧 Current Projects

### 1. ESP32_Temp & ESP32_MCP9808_AF - Temperature Monitoring
**Status:** ✅ Complete  
**Hardware:** ESP32-S3 Reverse TFT Feather + MCP9808  
**Features:**
- High-precision temperature (±0.25°C accuracy)
- Color-coded TFT display (240x135 ST7789)
- WiFi connectivity (optional)
- 5-second update interval
- STEMMA QT connection

**Quick Start:**
```bash
cd ESP32_MCP9808_AF
pio run -t upload
```

### 2. ESP32_MPU6050 - 6-Axis Motion Sensor
**Status:** ✅ Complete  
**Hardware:** ESP32-S3 Reverse TFT Feather + MPU6050  
**Features:**
- 3-axis accelerometer (±2g to ±16g)
- 3-axis gyroscope (±250 to ±2000 dps)
- Built-in temperature sensor
- Real-time motion visualization
- Motion magnitude calculation

**Quick Start:**
```bash
cd ESP32_MPU6050
pio run -t upload
```

### 3. ESP32_LSM9DS1_AF - 9-Axis Motion + Compass
**Status:** ✅ Complete  
**Hardware:** ESP32-S3 Reverse TFT Feather + LSM9DS1  
**Features:**
- 3-axis accelerometer
- 3-axis gyroscope
- 3-axis magnetometer (compass)
- Digital compass with heading calculation
- Graphical compass needle display
- Temperature sensing

**Quick Start:**
```bash
cd ESP32_LSM9DS1_AF
pio run -t upload
```

### 4. ESP32_MultiSensor_AF - Combined Adafruit Sensors
**Status:** ✅ Complete  
**Hardware:** ESP32-S3 + Qwiic Hub + MCP9808 + MPU6050 + LSM9DS1  
**Features:**
- Temperature monitoring
- Dual IMU system (6-axis + 9-axis)
- Compass heading
- Multi-sensor data fusion
- Comprehensive TFT display

**Quick Start:**
```bash
cd ESP32_MultiSensor_AF
pio run -t upload
```

### 5. ESP32_SEN_15219 - Air Quality Monitoring
**Status:** ✅ Complete  
**Hardware:** SparkFun Thing Plus ESP32-S3 + SEN-15219 (CCS811 + BME280)  
**Features:**
- CO2 measurement (400-8192 ppm)
- TVOC detection (0-1187 ppb)
- Temperature, humidity, pressure
- Altitude calculation
- Air quality interpretation
- Environmental compensation

**Quick Start:**
```bash
cd ESP32_SEN_15219
pio run -t upload
```

### 6. ESP32_SEN_18345 - Proximity & Light Detection
**Status:** ✅ Complete  
**Hardware:** SparkFun Thing Plus ESP32-S3 + SEN-18345 (VCNL4040)  
**Features:**
- IR proximity detection (0-20cm)
- Ambient light sensing (0-65535 lux)
- White light channel
- Object detection alerts
- Distance estimation
- 500ms fast polling

**Quick Start:**
```bash
cd ESP32_SEN_18345
pio run -t upload
```

### 7. ESP32_SEN_15335 - PIR Motion Detection
**Status:** ✅ Complete  
**Hardware:** SparkFun Thing Plus ESP32-S3 + SEN-15335 (EKMC4607112K)  
**Features:**
- Passive infrared motion detection
- 1-meter detection range (70° cone)
- Event counting and timestamps
- Detection rate calculation
- Session statistics
- 30-second warm-up period

**Quick Start:**
```bash
cd ESP32_SEN_15335
pio run -t upload
```

### 8. ESP32_MultiSensor_SFTP - Combined SparkFun Sensors
**Status:** ✅ Complete  
**Hardware:** SparkFun Thing Plus ESP32-S3 + Qwiic Hub + SEN-15219 + SEN-18345 + SEN-15335  
**Features:**
- Complete environmental monitoring (CO2, TVOC, temp, humidity, pressure)
- Proximity detection with ambient light
- PIR motion detection
- Multi-sensor data fusion
- Comprehensive logging
- Real-time alerts

**Quick Start:**
```bash
cd ESP32_MultiSensor_SFTP
pio run -t upload
```

## 🛠️ Hardware Requirements

### Development Boards
- **Adafruit ESP32-S3 Reverse TFT Feather** - Projects 1-4
  - Built-in 240x135 TFT display
  - STEMMA QT connector
  - 8MB Flash, 2MB PSRAM
  
- **SparkFun Thing Plus ESP32-S3** - Projects 5-8
  - Qwiic connector
  - LiPo charging circuit
  - 8MB Flash, 2MB PSRAM

### Sensors (Adafruit)
- **MCP9808** - High-accuracy temperature (±0.25°C)
- **MPU6050** - 6-axis accelerometer + gyroscope
- **LSM9DS1** - 9-axis IMU with magnetometer

### Sensors (SparkFun)
- **SEN-15219** - CCS811 (air quality) + BME280 (environmental)
- **SEN-18345** - VCNL4040 proximity + ambient light
- **SEN-15335** - PIR motion sensor (1m range)

### Connectivity
- **Qwiic/STEMMA QT Cables** - 4-pin JST SH
- **Qwiic MultiPort Hub** - For multi-sensor setups
- **USB-C Cables** - Programming and power
- **WiFi** - 2.4GHz networks supported

### Per-Project Requirements
See individual project README files for specific hardware lists and wiring diagrams.

## 📋 Software Requirements

### Development Environment
```bash
# Install PlatformIO Core
pip install platformio

# Or use PlatformIO IDE extension in:
# - VS Code
# - Cursor
# - Atom
```

### Supported Frameworks
- **Arduino Framework** (recommended for beginners)
- **ESP-IDF** (advanced features)

## 🔗 WiFi Configuration

Each project supports optional WiFi connectivity:

1. **Enable WiFi:** Set `#define ENABLE_WIFI 1` in code
2. **Configure credentials:** Update `ssid` and `password` variables
3. **Connection behavior:** Limited retry attempts, no auto-reconnect
4. **Data handling:** Local processing only (no external data transmission)

**Current WiFi Configuration:**
```cpp
const char* ssid = "Reddy";
const char* password = "12345678";
```

## 📊 Data Collection Philosophy

### Local-First Approach
- **Primary storage:** Local device (SD card, flash memory)
- **Network usage:** Status monitoring only
- **Privacy:** No automatic external data transmission
- **Control:** User decides what data to share and when

### Sensor Integration
- **Modular design:** Each sensor type in separate project
- **Standardized interfaces:** I2C via Qwiic/STEMMA QT
- **Multi-sensor systems:** Combined sensor projects for data fusion
- **Expandable:** Easy to add new sensor types

## 🎨 Project Categories

### Individual Sensors (Projects 1-3, 5-7)
- Single sensor focus
- Optimized for specific measurements
- Detailed sensor configuration
- Perfect for learning and testing

### Multi-Sensor Systems (Projects 4, 8)
- Multiple sensors on shared I2C bus
- Data fusion capabilities
- Comprehensive monitoring
- Advanced intrusion detection

## 🔌 Connection Methods

### Qwiic/STEMMA QT System
All projects use the plug-and-play Qwiic/STEMMA QT system:
- **No soldering required**
- **Standardized 4-pin JST SH connectors**
- **Daisy-chain multiple sensors**
- **Hot-swappable** (with care)
- **Color-coded wiring** (Red=3.3V, Black=GND, Blue=SDA, Yellow=SCL)

## 🔧 Development Guidelines

### Code Structure
```cpp
// Standard includes
#include <Arduino.h>
#include <WiFi.h>

// Feature flags
#define ENABLE_DISPLAY 1
#define ENABLE_WIFI 1
#define ENABLE_LOGGING 1

// Sensor-specific code
// Display functions
// WiFi management
// Main loop
```

### Naming Conventions
- **Projects:** `ESP32_[SensorType]` or `ESP32_SEN_[Model]`
- **Functions:** `camelCase`
- **Constants:** `UPPER_SNAKE_CASE`
- **Variables:** `snake_case`

## 📊 Sensor Comparison

| Project | Temp | Motion | Compass | Air Quality | Proximity | PIR |
|---------|------|--------|---------|-------------|-----------|-----|
| ESP32_MCP9808_AF | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| ESP32_MPU6050 | ✅ | ✅ (6-axis) | ❌ | ❌ | ❌ | ❌ |
| ESP32_LSM9DS1_AF | ✅ | ✅ (9-axis) | ✅ | ❌ | ❌ | ❌ |
| ESP32_MultiSensor_AF | ✅ | ✅ (both) | ✅ | ❌ | ❌ | ❌ |
| ESP32_SEN_15219 | ✅ | ❌ | ❌ | ✅ | ❌ | ❌ |
| ESP32_SEN_18345 | ❌ | ❌ | ❌ | ❌ | ✅ | ❌ |
| ESP32_SEN_15335 | ❌ | ❌ | ❌ | ❌ | ❌ | ✅ |
| ESP32_MultiSensor_SFTP | ✅ | ❌ | ❌ | ✅ | ✅ | ✅ |

## 🐛 Troubleshooting

### Common Issues
1. **Upload failures:** Check USB cable, enter boot mode manually
2. **WiFi connection:** Verify network name/password, signal strength
3. **Sensor readings:** Check I2C connections, sensor power
4. **Display issues:** Verify SPI pins, backlight connection

### Getting Help
- Check project-specific README files
- Review `docs/troubleshooting.md`
- Examine serial monitor output for error messages

## 📈 Development Status

### Completed (8 Projects + 1 Variant)
- ✅ **ESP32_Temp**: Temperature monitoring
- ✅ **ESP32_MCP9808_AF**: Temperature monitoring (Adafruit)
- ✅ **ESP32_MPU6050**: 6-axis motion detection
- ✅ **ESP32_LSM9DS1_AF**: 9-axis motion + compass
- ✅ **ESP32_MultiSensor_AF**: Combined Adafruit sensors
- ✅ **ESP32_SEN_15219**: Air quality + environmental (SparkFun)
- ✅ **ESP32_SEN_18345**: Proximity + ambient light (SparkFun)
- ✅ **ESP32_SEN_15335**: PIR motion detection (SparkFun)
- ✅ **ESP32_MultiSensor_SFTP**: Combined SparkFun sensors

### Features Implemented
- ✅ Single sensor projects
- ✅ Multi-sensor systems
- ✅ TFT display support (Adafruit projects)
- ✅ Serial logging (all projects)
- ✅ WiFi connectivity (optional)
- ✅ I2C auto-detection
- ✅ Graceful error handling
- ✅ Comprehensive documentation

### Future Enhancements
- 🔄 **Data Logging**: SD card storage
- 🔄 **Web Interface**: Real-time monitoring dashboard
- 🔄 **MQTT Integration**: IoT connectivity
- 🔄 **Data Analysis**: Pattern recognition algorithms
- 🔄 **Alert System**: Configurable thresholds and notifications

## 🤝 Contributing

### Adding New Sensor Projects
1. Create new folder: `ESP32_[SensorType]/`
2. Follow existing project structure
3. Update this README with project details
4. Include project-specific documentation

### Code Standards
- Use consistent formatting
- Include clear comments
- Test on hardware before committing
- Document any special requirements

## 📄 License

This project is open source. Individual sensor libraries may have their own licenses.

## 📞 Contact

For questions, issues, or suggestions, please create an issue in the repository.

## 🎓 Use Cases

### Security & Intrusion Detection
- **Motion Detection**: PIR sensors detect human presence
- **Environmental Changes**: Detect occupancy via CO2/temperature
- **Proximity Alerts**: IR sensors detect approaching objects
- **Multi-Modal Verification**: Combine multiple sensors for accuracy

### Smart Building & IoT
- **Climate Control**: Temperature/humidity-based HVAC
- **Air Quality Monitoring**: CO2 and TVOC tracking
- **Occupancy Detection**: Multiple detection methods
- **Energy Management**: Presence-based automation

### Research & Education
- **Sensor Learning**: Hands-on experience with various sensors
- **Data Collection**: Gather environmental datasets
- **Algorithm Development**: Test detection algorithms
- **IoT Prototyping**: Build complete monitoring systems

## 💡 Getting Started Guide

### For Beginners
1. **Start with ESP32_MCP9808_AF** - Simplest temperature monitoring
2. **Learn I2C basics** - Understand sensor communication
3. **Try ESP32_MPU6050** - Add motion sensing
4. **Explore ESP32_SEN_15219** - Add air quality monitoring

### For Advanced Users
1. **Jump to Multi-Sensor Projects** - Complex systems
2. **Customize sensor configurations** - Optimize for your needs
3. **Implement data fusion** - Combine sensor data
4. **Add data logging** - Store historical data

### Hardware Setup Tips
- Use **genuine Qwiic/STEMMA QT cables**
- Keep **cable lengths under 1 meter**
- **Power from USB** during development
- Mount sensors with **clear field of view**
- Allow **warm-up time** (especially CCS811 and PIR)

---

**Last Updated:** November 2025  
**Version:** 2.0.0  
**Status:** Complete - 9 Project Variants Operational
