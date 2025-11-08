# ESP32_LSM9DS1 - 9-Axis Motion & Compass Monitoring Project

Real-time 9-axis motion, orientation, and compass monitoring system using ESP32-S3 Reverse TFT Feather and LSM9DS1 sensor for IDS data collection.

## 🎯 Project Overview

This project monitors acceleration, magnetometer (compass), gyroscope (rotation), and temperature data using the LSM9DS1 9-axis motion sensor. It displays real-time data including compass heading on a color TFT screen. Designed as part of an intrusion detection system for advanced motion/orientation/direction monitoring.

## 🔧 Hardware Requirements

### Main Components
- **ESP32-S3 Reverse TFT Feather** (Adafruit)
- **LSM9DS1 9-DoF Accelerometer, Gyroscope, and Magnetometer Sensor** (Adafruit)
- **STEMMA QT Cable** (4-pin JST SH)
- **USB-C Cable** (for programming and power)

### Display Specifications
- **Screen**: 240x135 ST7789 TFT LCD
- **Connection**: Built-in SPI (GPIO 42, 40, 41)
- **Backlight**: GPIO 45 controlled

### Sensor Specifications
- **Accelerometer**: ±2g, ±4g, ±8g, ±16g selectable ranges
- **Magnetometer**: ±4, ±8, ±12, ±16 gauss selectable ranges
- **Gyroscope**: ±245, ±500, ±2000 degrees/sec selectable ranges
- **Temperature Sensor**: Built-in
- **Interface**: I2C (STEMMA QT)
- **Addresses**: 0x6B (accel/gyro), 0x1E (magnetometer)
- **Update Rate**: Up to 952 Hz

## 📋 Pin Configuration

| Component | ESP32-S3 Pin | Function |
|-----------|--------------|----------|
| LSM9DS1 SDA | GPIO 3 | I2C Data |
| LSM9DS1 SCL | GPIO 4 | I2C Clock |
| TFT CS | GPIO 42 | SPI Chip Select |
| TFT DC | GPIO 40 | Data/Command |
| TFT RST | GPIO 41 | Reset |
| Backlight | GPIO 45 | Backlight Control |

## 🚀 Quick Start

### 1. Hardware Setup
```
ESP32-S3 Feather ←→ LSM9DS1
     [STEMMA QT] ←→ [STEMMA QT]
     (4-wire cable)
```

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/ESP32_LSM9DS1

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
lsm.setupAccel(lsm.LSM9DS1_ACCELRANGE_2G);      // 2G, 4G, 8G, 16G
lsm.setupMag(lsm.LSM9DS1_MAGGAIN_4GAUSS);       // 4, 8, 12, 16 gauss
lsm.setupGyro(lsm.LSM9DS1_GYROSCALE_245DPS);    // 245, 500, 2000 dps
```

## 📊 Features

### 9-Axis Sensing
- **3-Axis Accelerometer**: Measures acceleration in X, Y, Z axes (m/s²)
- **3-Axis Magnetometer**: Measures magnetic field in X, Y, Z axes (gauss)
- **3-Axis Gyroscope**: Measures rotation in X, Y, Z axes (degrees/sec)
- **Temperature**: Built-in temperature sensor (°C)
- **Compass Heading**: Calculated direction (0-360 degrees)

### Display Features
- **Multi-sensor Display**: Shows all 9 axes of data
- **Compass Visualization**: Graphical compass needle pointing to heading
- **Heading Display**: Large numerical heading in degrees
- **Temperature Display**: Current sensor temperature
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
- **Serial Output**: Detailed data logging with heading

## 📈 Applications

### Navigation & Orientation
- **Compass**: Digital compass for direction finding
- **Tilt Compensation**: Advanced orientation tracking
- **Heading Tracking**: Monitor device direction
- **North Detection**: Find magnetic north

### Security & Monitoring
- **Intrusion Detection**: Detect vibrations and movement
- **Directional Monitoring**: Track which direction forces come from
- **Asset Protection**: Monitor valuable equipment position and orientation
- **Tamper Detection**: Detect rotation or repositioning

### Environmental Monitoring
- **Magnetic Anomalies**: Detect changes in magnetic field
- **Seismic Activity**: Detect earthquakes or tremors
- **Structural Health**: Monitor building orientation changes
- **Vehicle Tracking**: Detect motion and direction in vehicles

### Research & Development
- **Motion Analysis**: Study 3D movement patterns
- **Orientation Tracking**: Monitor device positioning in 3D space
- **Magnetic Field Mapping**: Survey magnetic environments
- **IMU Development**: Inertial Measurement Unit applications

## 🔍 Sensor Data Interpretation

### Accelerometer (m/s²)
- **At rest on flat surface**: X≈0, Y≈0, Z≈9.8 (gravity)
- **Tilt detection**: Changes in X, Y values
- **Impact detection**: Sudden spikes in magnitude
- **Free fall**: All values ≈0

### Magnetometer (gauss)
- **Earth's magnetic field**: ~0.25-0.65 gauss
- **Direction sensing**: Used to calculate heading
- **Interference**: Metal objects affect readings
- **Calibration**: Requires hard/soft iron compensation

### Gyroscope (degrees/sec)
- **No rotation**: All values ≈0
- **Rotation detection**: Non-zero values indicate rotation
- **Direction**: Sign indicates rotation direction
- **Speed**: Magnitude indicates rotation speed

### Compass Heading (degrees)
- **0° / 360°**: North
- **90°**: East
- **180°**: South
- **270°**: West

### Temperature (°C)
- **Ambient sensing**: Measures sensor temperature
- **Operating range**: -40°C to +85°C

## ⚙️ Calibration

The LSM9DS1 magnetometer requires calibration for accurate compass readings:

### Hard Iron Calibration
1. **Rotate sensor**: Slowly rotate in all directions (figure-8 pattern)
2. **Record min/max**: Note X, Y, Z min and max values
3. **Calculate offsets**: Offset = (max + min) / 2
4. **Apply corrections**: Subtract offsets from raw readings

### Soft Iron Calibration
1. **Create correction matrix**: Account for nearby magnetic materials
2. **Apply transformation**: Use 3x3 matrix multiplication
3. **Verify accuracy**: Check heading against known direction

### Quick Calibration
```cpp
// In setup(), wave sensor in figure-8 pattern for 30 seconds
// Library can auto-calibrate with sufficient motion
```

## 🛠️ Troubleshooting

### Sensor Not Detected
- Check STEMMA QT cable connection
- Verify I2C addresses (0x6B accel/gyro, 0x1E mag)
- Check power supply (3.3V)
- Try restarting the board

### Inaccurate Compass
- **Calibrate magnetometer** (rotate in figure-8)
- Move away from metal objects and electronics
- Avoid magnetic interference sources
- Check for hard/soft iron distortion

### Noisy Readings
- Keep sensor still during calibration
- Average multiple readings
- Check for loose connections
- Reduce sensor update rate

### Display Issues
- Verify backlight is on (GPIO 45)
- Check SPI connections
- Adjust text size/position

## 📚 Additional Resources

- [LSM9DS1 Datasheet](https://www.st.com/en/mems-and-sensors/lsm9ds1.html)
- [Adafruit LSM9DS1 Guide](https://learn.adafruit.com/adafruit-lsm9ds1-accelerometer-plus-gyro-plus-magnetometer-9-dof-breakout)
- [ESP32-S3 Feather TFT Guide](https://learn.adafruit.com/adafruit-esp32-s3-reverse-tft-feather)
- [Magnetometer Calibration Tutorial](https://learn.adafruit.com/adafruit-sensorlab-magnetometer-calibration)

## 🧭 Compass Usage Tips

- **Level the sensor**: Tilt affects compass accuracy
- **Calibrate regularly**: Magnetic fields change
- **Avoid interference**: Keep away from magnets, motors, speakers
- **Use tilt compensation**: For accurate heading when not level
- **Check declination**: Add/subtract magnetic declination for true north

## 📝 License

This project is part of the IDS Data Collection system.

## 👥 Contributing

Contributions welcome! Please test thoroughly, especially compass calibration, before submitting pull requests.
