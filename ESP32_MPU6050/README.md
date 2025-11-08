# ESP32_MPU6050 - Motion & Orientation Monitoring Project

Real-time motion and orientation monitoring system using ESP32-S3 Reverse TFT Feather and MPU-6050 sensor for IDS data collection.

## 🎯 Project Overview

This project monitors acceleration, gyroscope (rotation), and temperature data using the MPU-6050 6-axis motion sensor. It displays real-time data on a color TFT screen. Designed as part of an intrusion detection system for motion/vibration monitoring.

## 🔧 Hardware Requirements

### Main Components
- **ESP32-S3 Reverse TFT Feather** (Adafruit)
- **MPU-6050 6-DoF Accelerometer and Gyroscope Sensor** (Adafruit)
- **STEMMA QT Cable** (4-pin JST SH)
- **USB-C Cable** (for programming and power)

### Display Specifications
- **Screen**: 240x135 ST7789 TFT LCD
- **Connection**: Built-in SPI (GPIO 42, 40, 41)
- **Backlight**: GPIO 45 controlled

### Sensor Specifications
- **Accelerometer**: ±2g, ±4g, ±8g, ±16g selectable ranges
- **Gyroscope**: ±250, ±500, ±1000, ±2000 degrees/sec selectable ranges
- **Temperature Sensor**: Built-in
- **Interface**: I2C (STEMMA QT)
- **Address**: 0x68 (default)
- **Sample Rate**: Up to 1kHz

## 📋 Pin Configuration

| Component | ESP32-S3 Pin | Function |
|-----------|--------------|----------|
| MPU6050 SDA | GPIO 3 | I2C Data |
| MPU6050 SCL | GPIO 4 | I2C Clock |
| TFT CS | GPIO 42 | SPI Chip Select |
| TFT DC | GPIO 40 | Data/Command |
| TFT RST | GPIO 41 | Reset |
| Backlight | GPIO 45 | Backlight Control |

## 🚀 Quick Start

### 1. Hardware Setup
```
ESP32-S3 Feather ←→ MPU-6050
     [STEMMA QT] ←→ [STEMMA QT]
     (4-wire cable)
```

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/ESP32_MPU6050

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

**Sensor Ranges:**
```cpp
mpu.setAccelerometerRange(MPU6050_RANGE_8_G);   // 2G, 4G, 8G, 16G
mpu.setGyroRange(MPU6050_RANGE_500_DEG);        // 250, 500, 1000, 2000
mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);     // 5, 10, 21, 44, 94, 184, 260 Hz
```

## 📊 Features

### Motion Detection
- **3-Axis Accelerometer**: Measures acceleration in X, Y, Z axes (m/s²)
- **3-Axis Gyroscope**: Measures rotation in X, Y, Z axes (rad/s)
- **Temperature**: Built-in temperature sensor (°C)
- **Motion Magnitude**: Calculates total acceleration vector

### Display Modes
- **Acceleration Display**: Shows X, Y, Z acceleration values
- **Gyroscope Display**: Shows X, Y, Z rotation rates
- **Temperature Display**: Shows sensor temperature
- **Color Coding**: Background changes with motion intensity
  - 🔵 **Blue**: < 10 m/s² (Still/Minimal motion)
  - 🟢 **Green**: 10-12 m/s² (Light motion)
  - 🟡 **Yellow**: 12-15 m/s² (Moderate motion)
  - 🔴 **Red**: > 15 m/s² (Heavy motion)

### WiFi Connectivity
- **Connection**: Attempts WiFi connection twice at startup
- **No Auto-reconnect**: Prevents constant retry attempts
- **Local Only**: No external data transmission
- **Status Updates**: Reports connection status every 60 seconds

### Update Rate
- **Sensor Reading**: Every 2 seconds
- **Display Refresh**: Real-time with each reading
- **Serial Output**: Detailed data logging

## 📈 Applications

### Security & Monitoring
- **Intrusion Detection**: Detect vibrations from break-ins
- **Door/Window Monitoring**: Detect opening/closing events
- **Asset Protection**: Monitor valuable equipment for movement

### Environmental Monitoring
- **Seismic Activity**: Detect earthquakes or tremors
- **Structural Health**: Monitor building vibrations
- **Vehicle Tracking**: Detect motion patterns in vehicles

### Research & Development
- **Motion Analysis**: Study movement patterns
- **Vibration Testing**: Analyze equipment vibration
- **Orientation Tracking**: Monitor device positioning

## 🔍 Sensor Data Interpretation

### Accelerometer (m/s²)
- **At rest on flat surface**: X≈0, Y≈0, Z≈9.8 (gravity)
- **Tilt detection**: Changes in X, Y values
- **Impact detection**: Sudden spikes in magnitude
- **Free fall**: All values ≈0

### Gyroscope (rad/s)
- **No rotation**: All values ≈0
- **Rotation detection**: Non-zero values indicate rotation
- **Direction**: Sign indicates rotation direction
- **Speed**: Magnitude indicates rotation speed

### Temperature (°C)
- **Ambient sensing**: Measures sensor temperature
- **Drift correction**: Can be used to calibrate readings
- **Operating range**: -40°C to +85°C

## ⚙️ Calibration

The MPU-6050 may need calibration for best accuracy:

1. **Zero-point calibration**: Place sensor flat and still
2. **Record offsets**: Note X, Y, Z values when stationary
3. **Apply corrections**: Subtract offsets in software
4. **Verify**: Check that stationary readings are near zero

## 🛠️ Troubleshooting

### Sensor Not Detected
- Check STEMMA QT cable connection
- Verify I2C address (default 0x68)
- Check power supply (3.3V)

### Noisy Readings
- Reduce filter bandwidth (5-10 Hz for cleaner signal)
- Average multiple readings
- Check for loose connections

### Display Issues
- Verify backlight is on (GPIO 45)
- Check SPI connections
- Adjust text size/position

## 📚 Additional Resources

- [MPU-6050 Datasheet](https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/)
- [Adafruit MPU-6050 Guide](https://learn.adafruit.com/mpu6050-6-dof-accelerometer-and-gyro)
- [ESP32-S3 Feather TFT Guide](https://learn.adafruit.com/adafruit-esp32-s3-reverse-tft-feather)

## 📝 License

This project is part of the IDS Data Collection system.

## 👥 Contributing

Contributions welcome! Please test thoroughly before submitting pull requests.
