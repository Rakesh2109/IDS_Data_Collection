# SparkFun_Proximity_6 - Proximity & Ambient Light Sensor

Real-time proximity detection and ambient light monitoring using SparkFun Thing Plus ESP32-S3 and SEN-18345 (VCNL4040) for intrusion detection and object sensing applications.

## 🎯 Project Overview

This project uses the VCNL4040 proximity sensor to detect nearby objects and measure ambient light levels. The sensor combines IR proximity detection with ambient light sensing, making it ideal for intrusion detection systems, presence sensing, touchless interfaces, and automated lighting control.

## 🔧 Hardware Requirements

### Main Components
- **SparkFun Thing Plus - ESP32-S3** (DEV-20168)
- **SparkFun Proximity Sensor Breakout - 20cm, VCNL4040** (SEN-18345)
- **Qwiic Cable** (4-pin JST SH) - PRT-14427
- **USB-C Cable** (for programming and power)

### Board Specifications
- **MCU**: ESP32-S3-WROOM-1 (Dual-core Xtensa LX7)
- **RAM**: 512KB SRAM + 2MB PSRAM
- **Flash**: 8MB
- **Qwiic Connector**: Built-in I2C connector
- **USB**: Native USB (CDC serial)

### Sensor Specifications - SEN-18345 (VCNL4040)

**Proximity Sensor**
- **Detection Range**: Up to 20cm (8 inches)
- **Technology**: IR LED + photodiode
- **Resolution**: 16-bit (0-65535)
- **LED Current**: Adjustable 50-200mA
- **Response Time**: ~10ms

**Ambient Light Sensor (ALS)**
- **Range**: 0.0125 to 6553.5 lux
- **Resolution**: 16-bit
- **Integration Time**: 80ms, 160ms, 320ms, 640ms
- **White Light Detection**: Separate white channel

**General**
- **Interface**: I2C (address: 0x60)
- **Supply Voltage**: 3.3V
- **Power Consumption**: ~1mA active

## 📋 Pin Configuration

| Component | ESP32-S3 Pin | Function |
|-----------|--------------|----------|
| Qwiic SDA | GPIO 21 | I2C Data |
| Qwiic SCL | GPIO 22 | I2C Clock |
| Qwiic 3.3V | 3.3V | Power |
| Qwiic GND | GND | Ground |

## 🚀 Quick Start

### 1. Hardware Setup
```
SparkFun Thing Plus ESP32-S3
         [Qwiic Port]
              ↓
   SEN-18345 VCNL4040
  (Proximity Sensor)
```

**Connection Steps:**
1. Connect Qwiic cable from ESP32-S3 to VCNL4040
2. Connect USB-C cable to ESP32-S3
3. Sensor ready (no additional power needed)

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/SparkFun_Proximity_6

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

**Detection Threshold:**
```cpp
#define PROXIMITY_THRESHOLD 1000  // Adjust sensitivity
// Higher = closer detection
// Lower = farther detection
```

**LED Current (Range):**
```cpp
proximitySensor.setLEDCurrent(200);  // 50-200mA
// Higher = longer range, more power
// Lower = shorter range, less power
```

## 📊 Features

### Proximity Detection
- **Object Detection**: Detects objects up to 20cm away
- **Real-time Alerts**: Immediate notification on detection
- **Distance Estimation**: Approximate distance calculation
- **Adjustable Threshold**: Customizable detection sensitivity
- **High Resolution**: 16-bit proximity values

### Ambient Light Sensing
- **Light Level**: Measures 0-65535 lux
- **White Light**: Separate white light channel
- **Auto Interpretation**: Dark/Dim/Normal/Bright categories
- **Fast Response**: 80ms integration time

### System Features
- **Fast Polling**: 500ms sensor reading for responsive detection
- **State Change Detection**: Alerts only on enter/exit events
- **Detailed Logging**: Comprehensive data every 2 seconds
- **WiFi Connectivity**: Optional network connection
- **I2C Auto-Detection**: Automatic sensor discovery

## 📈 Applications

### Intrusion Detection
- **Perimeter Security**: Detect objects entering restricted areas
- **Door/Window Monitoring**: Detect opening/closing events
- **Motion Detection**: Trigger on nearby movement
- **Access Control**: Verify presence in secure zones

### Automation & Control
- **Automatic Lighting**: Turn on lights when person approaches
- **Touchless Switches**: Gesture-based control
- **Presence Detection**: Occupancy sensing for HVAC
- **Smart Appliances**: Proximity-based device activation

### Industrial Applications
- **Object Counting**: Count items on conveyor belt
- **Level Detection**: Monitor fill levels in containers
- **Collision Avoidance**: Prevent robot/equipment collisions
- **Quality Control**: Detect missing components

### User Interface
- **Touchless Buttons**: Hover-to-activate interfaces
- **Gesture Recognition**: Simple hand gesture detection
- **Display Wake-up**: Activate screens on approach
- **Interactive Exhibits**: Museum/gallery installations

## 🔍 Understanding Proximity Values

### Proximity Reading Scale
| Value | Distance | Description |
|-------|----------|-------------|
| 0-100 | > 20cm | Out of range / No object |
| 100-500 | ~15-20cm | Far detection |
| 500-2000 | ~5-15cm | Medium range |
| 2000-10000 | ~2-5cm | Close range |
| > 10000 | < 2cm | Very close |

**Note**: Values depend on object size, reflectivity, and LED current.

### Ambient Light Levels
| Lux Range | Condition | Examples |
|-----------|-----------|----------|
| 0-100 | Dark | Night, closed room |
| 100-1000 | Dim | Indoor evening, office |
| 1000-10000 | Normal | Indoor daytime, overcast |
| > 10000 | Bright | Direct sunlight, outdoors |

## 🛠️ Troubleshooting

### Sensor Not Detected
- Check Qwiic cable connection
- Verify I2C address (0x60)
- Ensure power supply is stable
- Try I2C bus scan

### No Proximity Detection
- Check LED is functioning (faint red glow)
- Increase LED current (`setLEDCurrent(200)`)
- Lower detection threshold
- Ensure no obstructions between sensor and target
- Clean sensor surface

### Erratic Readings
- Shield from ambient IR sources (sunlight, remotes)
- Increase integration time for stability
- Add averaging of multiple readings
- Check for loose connections

### False Detections
- Raise detection threshold
- Reduce LED current
- Add dead-zone filtering in code
- Shield sensor from environmental IR

### Poor Range
- Increase LED current to maximum (200mA)
- Use longer integration time (8T)
- Target large, reflective objects
- Remove any obstructions

## ⚙️ Calibration

### Distance Calibration
```cpp
// Measure proximity values at known distances
// Example measurements:
// 2cm:  10000
// 5cm:  5000
// 10cm: 2000
// 15cm: 500
// 20cm: 100

// Create lookup table or formula
float distance = calculateDistance(proximityValue);
```

### Threshold Adjustment
```cpp
// Test with your target object
// Read proximity value when object is at desired distance
// Set threshold slightly below that value

#define PROXIMITY_THRESHOLD 1500  // Adjust based on testing
```

### Ambient Light Calibration
The sensor is factory calibrated for ambient light. No user calibration needed.

## 📚 Additional Resources

### Documentation
- [SparkFun Thing Plus ESP32-S3](https://www.sparkfun.com/products/20168)
- [SEN-18345 Hookup Guide](https://learn.sparkfun.com/tutorials/qwiic-proximity-sensor-vcnl4040-hookup-guide)
- [VCNL4040 Datasheet](https://www.vishay.com/docs/84274/vcnl4040.pdf)

### Example Code
- [SparkFun VCNL4040 Library](https://github.com/sparkfun/SparkFun_VCNL4040_Arduino_Library)
- [Library Examples](https://github.com/sparkfun/SparkFun_VCNL4040_Arduino_Library/tree/master/examples)

### Related Sensors
- VCNL4010: Older version (0-200mm range)
- VL53L1X: Time-of-flight (up to 4m range)
- APDS-9960: RGB+gesture sensor

## 💡 Tips for Best Results

### Optimal Detection
1. **Mount Sensor Facing Target**: Clear line of sight
2. **Avoid Sunlight**: IR interference from sun
3. **Use Dark Housing**: Prevent stray light
4. **Stable Mounting**: Reduce vibration effects
5. **Target Reflectivity**: Light/reflective objects = better range

### Power Optimization
- Lower LED current if range not needed
- Use shorter integration times
- Power down between readings
- Average fewer samples

### Range Extension
- Maximum LED current (200mA)
- Longer integration time (8T)
- Target large, light-colored objects
- Shield from ambient light

## 🔋 Power Consumption

| Mode | Current | Notes |
|------|---------|-------|
| Active (200mA LED) | ~201mA | Maximum range |
| Active (100mA LED) | ~101mA | Medium range |
| Active (50mA LED) | ~51mA | Short range |
| Standby | ~1mA | All sensors powered |
| Sleep | <1µA | Sensors powered down |

**ESP32-S3**: Add ~40-80mA for MCU operation

## 📝 License

This project is part of the IDS Data Collection system.

## 👥 Contributing

Contributions welcome! Please test with various objects and lighting conditions before submitting pull requests.

## ⚠️ Safety Notes

1. **IR LED**: Low power, but avoid staring directly at sensor
2. **Not for Safety**: Use certified sensors for safety-critical applications
3. **Object Detection Only**: Cannot identify specific objects
4. **Range Limits**: Maximum 20cm effective range
5. **False Positives**: May trigger on IR reflections or ambient sources

## 🎓 Technical Details

### How It Works
1. **IR LED**: Emits infrared light pulses
2. **Photodiode**: Detects reflected IR light
3. **Signal Processing**: Converts to 16-bit proximity value
4. **Ambient Compensation**: Subtracts background light
5. **Digital Output**: I2C communication to ESP32

### Detection Factors
- **Object Size**: Larger objects = better detection
- **Reflectivity**: Shiny/white = longer range
- **Angle**: Best when perpendicular to surface
- **Ambient IR**: Sunlight reduces effective range
- **Temperature**: Minimal effect on performance
