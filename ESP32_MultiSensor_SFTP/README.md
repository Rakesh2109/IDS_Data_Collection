# ESP32_MultiSensor_SFTP - SparkFun Multi-Sensor System

Comprehensive multi-sensor monitoring system combining environmental, proximity, and motion detection using SparkFun Thing Plus ESP32-S3 with multiple Qwiic sensors for advanced IDS data collection.

## 🎯 Project Overview

This project integrates three SparkFun sensor systems on a single I2C bus through a Qwiic hub: environmental monitoring (CCS811 + BME280), proximity detection (VCNL4040), and motion detection (PIR). This provides complete environmental awareness, air quality monitoring, object detection, and intrusion detection in one comprehensive system.

## 🔧 Hardware Requirements

### Main Components
- **SparkFun Thing Plus - ESP32-S3** (DEV-20168)
- **SparkFun Qwiic MultiPort Hub** (or equivalent)
- **SparkFun Environmental Combo Breakout - CCS811/BME280** (SEN-15219)
- **SparkFun Proximity Sensor Breakout - VCNL4040** (SEN-18345)
- **SparkFun Qwiic PIR - 1m (EKMC4607112K)** (SEN-15335)
- **Qwiic Cables** (4-pin JST SH) - 4 cables needed
- **USB-C Cable** (for programming and power)

### System Architecture
```
SparkFun Thing Plus ESP32-S3
         [Qwiic Port]
              ↓
    Qwiic MultiPort Hub
         ├─→ SEN-15219 (CCS811 + BME280)
         │   ├── Air Quality (CO2, TVOC)
         │   └── Environmental (Temp, Humidity, Pressure)
         ├─→ SEN-18345 (VCNL4040)
         │   ├── Proximity Detection (0-20cm)
         │   └── Ambient Light Sensing
         └─→ SEN-15335 (PIR Motion)
             └── Motion Detection (1m range)
```

### I2C Addresses
| Sensor | I2C Address | Function |
|--------|-------------|----------|
| BME280 | 0x77 or 0x76 | Environmental |
| CCS811 | 0x5B | Air Quality |
| VCNL4040 | 0x60 | Proximity/Ambient |
| Qwiic PIR | 0x12 | Motion Detection |

## 📋 Pin Configuration

| Component | ESP32-S3 Pin | Function |
|-----------|--------------|----------|
| Hub SDA | GPIO 21 | I2C Data |
| Hub SCL | GPIO 22 | I2C Clock |
| USB Data | USB-C | Programming/Serial |
| Power | USB-C/LiPo | 5V/3.7V |

## 🚀 Quick Start

### 1. Hardware Setup
```
Step 1: Connect ESP32-S3 to Qwiic Hub
   Thing Plus STEMMA QT → Hub Input Port

Step 2: Connect Sensors to Hub
   Hub Port 1 → SEN-15219 (Environmental)
   Hub Port 2 → SEN-18345 (Proximity)
   Hub Port 3 → SEN-15335 (PIR Motion)

Note: All sensors share the same I2C bus
```

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/ESP32_MultiSensor_SFTP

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
#define ENABLE_WIFI 1           // 1=ON, 0=OFF
#define ENABLE_ENVIRONMENTAL 1  // CCS811 + BME280
#define ENABLE_PROXIMITY 1      // VCNL4040
#define ENABLE_PIR 1            // PIR Motion
```

## 📊 Features

### Environmental Monitoring (SEN-15219)
- **Temperature**: High-precision (±1°C)
- **Humidity**: Relative humidity (±3%)
- **Pressure**: Barometric pressure (±1 hPa)
- **Altitude**: Calculated from pressure
- **CO2**: Air quality (400-8192 ppm)
- **TVOC**: Volatile organic compounds (0-1187 ppb)
- **Cross-Calibration**: BME280 improves CCS811 accuracy

### Proximity Detection (SEN-18345)
- **Proximity**: IR-based detection (0-20cm)
- **Ambient Light**: Lux measurement
- **White Light**: Separate white channel
- **Object Detection**: Automatic threshold detection
- **Fast Response**: Sub-second detection time

### Motion Detection (SEN-15335)
- **PIR Sensor**: Passive infrared motion detection
- **Range**: Up to 1 meter (70° cone)
- **Event Counting**: Tracks total detections
- **Timestamp**: Records detection times
- **Detection Rate**: Calculates events per minute
- **Debounce**: Hardware + software filtering

### System Features
- **Multi-Sensor Integration**: All sensors on one I2C bus
- **I2C Bus Scanning**: Automatic sensor discovery
- **Graceful Degradation**: Works with any sensor combination
- **Real-time Monitoring**: Continuous data collection
- **WiFi Connectivity**: Optional network connection
- **Comprehensive Logging**: Detailed serial output
- **Session Statistics**: Runtime and detection rates

## 📈 Applications

### Complete Intrusion Detection System
- **Environmental Baseline**: Normal conditions monitoring
- **Motion Detection**: PIR triggers on movement
- **Proximity Alert**: Object detection near sensor
- **Air Quality Changes**: Detect human presence via CO2
- **Multi-Modal Verification**: Combine multiple sensors for accuracy

### Smart Building Automation
- **Occupancy Detection**: Multiple methods (PIR, CO2, proximity)
- **Climate Control**: Temperature/humidity-based HVAC
- **Lighting Control**: Ambient light + motion triggers
- **Air Quality Management**: CO2-based ventilation
- **Energy Optimization**: Presence-based power management

### Security & Surveillance
- **Perimeter Security**: Proximity + motion detection
- **Access Control**: Multi-factor presence verification
- **Tamper Detection**: Environmental changes
- **Area Monitoring**: Comprehensive coverage
- **Alert System**: Multiple trigger conditions

### Environmental Research
- **Indoor Air Quality**: Comprehensive IAQ monitoring
- **Occupancy Studies**: Human presence patterns
- **Climate Monitoring**: Temperature/humidity tracking
- **Activity Analysis**: Motion patterns over time
- **Energy Studies**: Occupancy vs. environmental data

## 🔍 Data Interpretation

### Environmental Data
| Parameter | Good Range | Action Needed |
|-----------|------------|---------------|
| Temperature | 18-24°C | Outside: adjust HVAC |
| Humidity | 30-50% | < 30%: humidify, > 50%: dehumidify |
| CO2 | 400-1000 ppm | > 1000: ventilate |
| TVOC | < 220 ppb | > 660: identify source |
| Pressure | Local baseline | Track weather changes |

### Detection Thresholds
- **Proximity**: > 1000 = object detected
- **Motion**: Any PIR trigger = motion detected
- **Ambient Light**: 0-100 dark, 1000+ bright
- **CO2 Rise**: Indicates human presence

## 🛠️ Troubleshooting

### No Sensors Detected
1. Check all Qwiic cable connections
2. Verify hub has power (LED indicator)
3. Run I2C scanner (automatic at startup)
4. Try sensors individually to isolate issue
5. Check for damaged cables

### CCS811 Issues
- Allow 20-minute warm-up for accuracy
- Wait 48 hours for baseline calibration
- Ensure good airflow
- Check for sensor contamination

### VCNL4040 No Detection
- Increase LED current
- Clean sensor surface
- Check for IR interference (sunlight)
- Verify object is reflective

### PIR False Triggers
- Allow full 30-second warm-up
- Shield from heat sources
- Increase debounce time
- Avoid air vents/fans
- Check for temperature fluctuations

### I2C Communication Errors
- Reduce I2C clock speed to 100kHz
- Check cable lengths (< 1m recommended)
- Verify power supply is stable
- Add pull-up resistors if needed

## ⚙️ Calibration

### System Calibration Steps
1. **Power On**: Wait for all sensors to initialize
2. **CCS811 Baseline**: Run 48 hours in clean air
3. **PIR Warm-up**: 30 seconds minimum
4. **Environmental**: Record baseline values
5. **Proximity**: Test with target objects

### Sensor-Specific Calibration
See individual sensor documentation:
- [SparkFun_Environmental_5](../SparkFun_Environmental_5/README.md)
- [SparkFun_Proximity_6](../SparkFun_Proximity_6/README.md)
- [SparkFun_PIR_7](../SparkFun_PIR_7/README.md)

## 📚 Additional Resources

### Documentation
- [SparkFun Thing Plus ESP32-S3](https://www.sparkfun.com/products/20168)
- [Qwiic MultiPort Hub](https://www.sparkfun.com/products/18012)
- [SEN-15219 Guide](https://learn.sparkfun.com/tutorials/sparkfun-environmental-combo-breakout-hookup-guide)
- [SEN-18345 Guide](https://learn.sparkfun.com/tutorials/qwiic-proximity-sensor-vcnl4040-hookup-guide)
- [SEN-15335 Guide](https://learn.sparkfun.com/tutorials/qwiic-pir-hookup-guide)

### Libraries
- [SparkFun CCS811 Library](https://github.com/sparkfun/SparkFun_CCS811_Arduino_Library)
- [SparkFun BME280 Library](https://github.com/sparkfun/SparkFun_BME280_Arduino_Library)
- [SparkFun VCNL4040 Library](https://github.com/sparkfun/SparkFun_VCNL4040_Arduino_Library)
- [SparkFun Qwiic PIR Library](https://github.com/sparkfun/SparkFun_Qwiic_PIR_Arduino_Library)

## 💡 Tips for Best Results

### Sensor Placement
1. **Environmental**: Central location, away from direct airflow
2. **Proximity**: Clear line of sight to target area
3. **PIR**: Mount 2-2.5m high, facing crossing motion
4. **All**: Stable mounting, avoid vibration

### Power Considerations
- **Total Current**: ~250-300mA active (all sensors + ESP32)
- **USB Power**: Adequate for development
- **Battery**: Use 2000+ mAh LiPo for portable operation
- **Power Budget**: CCS811 heater draws most current

### Performance Optimization
- Use 100kHz I2C for stability
- Read sensors at appropriate intervals (10s recommended)
- Check PIR continuously for fast motion response
- Average environmental readings for stability
- Minimize I2C bus length

## 🔋 Power Consumption

| Component | Current (mA) | Notes |
|-----------|--------------|-------|
| ESP32-S3 | 40-80 | Active operation |
| CCS811 | ~30 | Heater active |
| BME280 | <1 | Always on |
| VCNL4040 | ~1 | LEDs pulsed |
| PIR | <1 | Very low power |
| **Total** | **~70-110** | All sensors active |

## 🎓 System Integration

### Data Fusion Possibilities
- **Occupancy Confidence**: Combine PIR + CO2 + Proximity
- **Environmental Context**: Link air quality to occupancy
- **Smart Triggers**: Multiple sensor confirmation
- **False Alarm Reduction**: Cross-check sensors
- **Activity Recognition**: Pattern analysis across sensors

### Example Logic
```cpp
// High-confidence occupancy detection
bool isOccupied() {
  return (motionDetected && co2 > 800) || 
         (objectDetected && motionDetected);
}

// Environmental anomaly
bool needsVentilation() {
  return (co2 > 1000 || tvoc > 660) && 
         temperature > 25;
}
```

## 📝 License

This project is part of the IDS Data Collection system.

## 👥 Contributing

Contributions welcome! Please test with all sensor combinations before submitting pull requests.

## ⚠️ Important Notes

1. **I2C Address Conflicts**: Current sensors have no conflicts
2. **Power Requirements**: Ensure adequate power supply
3. **Warm-up Time**: CCS811 (20s) + PIR (30s) = 50s total
4. **Baseline Calibration**: CCS811 needs 48 hours
5. **Cable Length**: Keep I2C cables short (< 1m)
6. **Hub Capacity**: Most hubs support 4-8 devices
7. **Not Safety Critical**: For monitoring only, not life-safety

## 🏆 System Advantages

### Comprehensive Monitoring
✅ Environmental (6 parameters)  
✅ Motion detection (PIR)  
✅ Proximity detection (IR)  
✅ Air quality (CO2 + TVOC)  
✅ Climate (temp, humidity, pressure)  
✅ Light levels (ambient + white)  

### Easy Integration
✅ Single I2C bus  
✅ Plug-and-play Qwiic connectors  
✅ No address conflicts  
✅ Individual sensor enable/disable  
✅ Graceful degradation  
✅ Automatic sensor discovery  

### Practical Applications
✅ Complete IDS system  
✅ Smart building automation  
✅ Energy management  
✅ Indoor air quality monitoring  
✅ Security & surveillance  
✅ Research & data collection  
