# ESP32_MultiSensor - Combined Multi-Sensor Monitoring System

Real-time monitoring of multiple sensors connected through a Qwiic/STEMMA QT hub using ESP32-S3 Reverse TFT Feather for comprehensive IDS data collection.

## 🎯 Project Overview

This project combines three sensors on a single I2C bus through a SparkFun Qwiic MultiPort Hub, providing comprehensive environmental and motion data: temperature, 6-axis motion (MPU6050), and 9-axis motion with compass (LSM9DS1). All data is displayed on a color TFT screen with real-time visualization.

## 🔧 Hardware Requirements

### Main Components
- **ESP32-S3 Reverse TFT Feather** (Adafruit)
- **SparkFun Qwiic MultiPort Hub** (or equivalent STEMMA QT hub)
- **MCP9808 High Accuracy I2C Temperature Sensor** (Adafruit)
- **MPU-6050 6-DoF Accelerometer and Gyroscope** (Adafruit)
- **LSM9DS1 9-DoF Accelerometer, Gyroscope, and Magnetometer** (Adafruit)
- **STEMMA QT Cables** (4-pin JST SH) - 4 cables needed
- **USB-C Cable** (for programming and power)

### Display Specifications
- **Screen**: 240x135 ST7789 TFT LCD
- **Connection**: Built-in SPI (GPIO 42, 40, 41)
- **Backlight**: GPIO 45 controlled

### Sensor Hub Configuration
```
ESP32-S3 Feather
    ↓ (STEMMA QT Cable)
SparkFun Qwiic MultiPort Hub
    ├─→ MCP9808  (Temperature Sensor)
    ├─→ MPU6050  (6-Axis IMU)
    └─→ LSM9DS1  (9-Axis IMU with Magnetometer)
```

### I2C Addresses
| Sensor | I2C Address | Function |
|--------|-------------|----------|
| MCP9808 | 0x18 | Temperature |
| MPU6050 | 0x68 | Accel/Gyro (6-axis) |
| LSM9DS1 Accel/Gyro | 0x6B | Accel/Gyro (9-axis) |
| LSM9DS1 Mag | 0x1E | Magnetometer |

## 📋 Pin Configuration

| Component | ESP32-S3 Pin | Function |
|-----------|--------------|----------|
| Hub SDA | GPIO 3 | I2C Data |
| Hub SCL | GPIO 4 | I2C Clock |
| TFT CS | GPIO 42 | SPI Chip Select |
| TFT DC | GPIO 40 | Data/Command |
| TFT RST | GPIO 41 | Reset |
| Backlight | GPIO 45 | Backlight Control |

## 🚀 Quick Start

### 1. Hardware Setup
```
Step 1: Connect ESP32-S3 to Qwiic Hub
   ESP32-S3 STEMMA QT → Hub Input Port

Step 2: Connect Sensors to Hub
   Hub Port 1 → MCP9808
   Hub Port 2 → MPU6050
   Hub Port 3 → LSM9DS1

Note: All sensors share the same I2C bus through the hub
```

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/ESP32_MultiSensor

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

// Individual sensor enable/disable
#define ENABLE_MCP9808 1  // Temperature sensor
#define ENABLE_MPU6050 1  // 6-axis IMU
#define ENABLE_LSM9DS1 1  // 9-axis IMU
```

## 📊 Features

### Multi-Sensor Data Collection
- **Temperature**: MCP9808 high-accuracy (±0.25°C)
- **6-Axis Motion**: MPU6050 accelerometer + gyroscope
- **9-Axis Motion**: LSM9DS1 accelerometer + gyroscope + magnetometer
- **Compass Heading**: Calculated from LSM9DS1 magnetometer
- **Simultaneous Reading**: All sensors read every 2 seconds

### Display Features
- **Compact Multi-Sensor View**: All data on one screen
- **Color-Coded Sensors**:
  - 🔵 **Cyan**: Temperature (MCP9808)
  - 🟢 **Green**: MPU6050 6-axis data
  - 🟡 **Yellow**: LSM9DS1 9-axis data
  - 🟣 **Magenta**: Compass heading
- **Compass Visualization**: Graphical needle showing direction
- **Real-time Updates**: Refreshes every 2 seconds
- **Sensor Status**: Shows which sensors are active/inactive

### System Features
- **I2C Bus Scanning**: Automatic detection of connected sensors
- **Graceful Degradation**: Works with any combination of sensors
- **Error Handling**: Continues operation if sensors fail
- **WiFi Connectivity**: Optional network connection
- **Detailed Serial Output**: Formatted data logging

## 📈 Data Output Format

### Serial Monitor Output
```
========================================
          MULTI-SENSOR READING
========================================

[MCP9808 - Temperature Sensor]
  Temperature: 24.56 °C

[MPU6050 - 6-Axis IMU]
  Accel (m/s²): X=0.12 Y=-0.34 Z=9.78
  Gyro (rad/s): X=0.01 Y=-0.02 Z=0.00
  Temperature: 25.3 °C

[LSM9DS1 - 9-Axis IMU]
  Accel (m/s²): X=0.15 Y=-0.28 Z=9.81
  Mag (gauss):  X=0.23 Y=-0.15 Z=0.42
  Gyro (dps):   X=0.52 Y=-0.31 Z=0.08
  Heading: 315.8 degrees
  Temperature: 24.8 °C

========================================
```

## 🔍 Applications

### Comprehensive IDS Monitoring
- **Environmental**: Temperature monitoring (MCP9808)
- **Motion Detection**: Dual IMU redundancy for reliability
- **Orientation Tracking**: 3D position and rotation
- **Compass/Direction**: Detect directional changes
- **Vibration Analysis**: Compare readings from two IMUs

### Advanced Use Cases
- **Sensor Fusion**: Combine data from multiple IMUs
- **Redundancy**: Backup sensors for critical applications
- **Calibration**: Cross-check sensor accuracy
- **Research**: Compare MPU6050 vs LSM9DS1 performance
- **Navigation**: Full 9-axis AHRS system capability

## 🛠️ Troubleshooting

### I2C Address Conflicts
The sensors use different addresses, so no conflicts occur:
- MCP9808: 0x18
- MPU6050: 0x68
- LSM9DS1: 0x6B (accel/gyro) + 0x1E (mag)

### Sensor Not Detected
1. Check STEMMA QT cable connections
2. Verify hub has power
3. Run I2C scanner (included at startup)
4. Try connecting sensor directly to ESP32

### Hub Issues
- Ensure hub is powered (LED indicator)
- Try different hub ports
- Check for loose connections
- Verify cable orientation (keyed connectors)

### Performance Issues
- Reduce sensor update rate
- Disable unused sensors
- Lower I2C clock speed (from 400kHz to 100kHz)

## ⚙️ Sensor Comparison

| Feature | MCP9808 | MPU6050 | LSM9DS1 |
|---------|---------|---------|---------|
| Temperature | ✅ ±0.25°C | ✅ Basic | ✅ Basic |
| Accelerometer | ❌ | ✅ 3-axis | ✅ 3-axis |
| Gyroscope | ❌ | ✅ 3-axis | ✅ 3-axis |
| Magnetometer | ❌ | ❌ | ✅ 3-axis |
| Compass | ❌ | ❌ | ✅ Yes |
| Update Rate | Low | High | High |
| Best For | Temp | Motion | Navigation |

## 📚 Additional Resources

- [SparkFun Qwiic MultiPort Hub](https://www.sparkfun.com/products/18012)
- [STEMMA QT Connection Guide](https://learn.adafruit.com/introducing-adafruit-stemma-qt)
- [MCP9808 Datasheet](https://www.microchip.com/en-us/product/MCP9808)
- [MPU-6050 Datasheet](https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/)
- [LSM9DS1 Datasheet](https://www.st.com/en/mems-and-sensors/lsm9ds1.html)
- [ESP32-S3 Feather TFT Guide](https://learn.adafruit.com/adafruit-esp32-s3-reverse-tft-feather)

## 🔌 I2C Bus Notes

### Advantages of Hub Design
- ✅ Single I2C bus - simple wiring
- ✅ Hot-swappable sensors
- ✅ Easy expansion (add more sensors)
- ✅ No address conflicts with current sensors
- ✅ Powered from ESP32

### Limitations
- ⚠️ Max I2C bus length: ~1 meter
- ⚠️ Total bus capacitance limits
- ⚠️ Shared bandwidth between sensors
- ⚠️ Hub adds slight latency

## 💡 Tips for Best Results

1. **Sensor Placement**: Keep hub and sensors close together
2. **Cable Quality**: Use genuine STEMMA QT/Qwiic cables
3. **Power Supply**: Ensure ESP32 has adequate power (all sensors draw current)
4. **Calibration**: Calibrate each sensor individually first
5. **Testing**: Test each sensor alone before combining
6. **Orientation**: Mount sensors in consistent orientation for data fusion

## 📝 License

This project is part of the IDS Data Collection system.

## 👥 Contributing

Contributions welcome! Test with different sensor combinations before submitting pull requests.

## 🎓 Learning Resources

This project demonstrates:
- I2C multi-sensor systems
- Hub/bus architecture
- Sensor fusion concepts
- Real-time data visualization
- Graceful error handling
- Modular sensor integration
