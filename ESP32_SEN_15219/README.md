# SparkFun_Environmental - Air Quality & Environmental Monitoring

Real-time air quality and environmental monitoring system using SparkFun Thing Plus ESP32-S3 and SEN-15219 (CCS811 + BME280) for comprehensive IDS environmental data collection.

## 🎯 Project Overview

This project monitors air quality (CO2, TVOC), temperature, humidity, and barometric pressure using the SparkFun Environmental Combo Breakout (SEN-15219). The CCS811 measures indoor air quality while the BME280 provides accurate environmental readings. Perfect for intrusion detection systems, indoor air quality monitoring, and environmental sensing.

## 🔧 Hardware Requirements

### Main Components
- **SparkFun Thing Plus - ESP32-S3** (DEV-20168)
- **SparkFun Environmental Combo Breakout - CCS811/BME280** (SEN-15219)
- **Qwiic Cable** (4-pin JST SH) - PRT-14427
- **USB-C Cable** (for programming and power)

### Board Specifications
- **MCU**: ESP32-S3-WROOM-1 (Dual-core Xtensa LX7)
- **RAM**: 512KB SRAM + 2MB PSRAM
- **Flash**: 8MB
- **Qwiic Connector**: Built-in I2C connector
- **USB**: Native USB (CDC serial)

### Sensor Specifications - SEN-15219

**CCS811 - Air Quality Sensor**
- **CO2 Range**: 400 - 8192 ppm
- **TVOC Range**: 0 - 1187 ppb
- **Interface**: I2C (address: 0x5B)
- **Warm-up Time**: 20 minutes for best accuracy
- **Update Rate**: 1 second (configurable)

**BME280 - Environmental Sensor**
- **Temperature**: -40°C to +85°C (±1°C accuracy)
- **Humidity**: 0-100% RH (±3% accuracy)
- **Pressure**: 300-1100 hPa (±1 hPa accuracy)
- **Interface**: I2C (address: 0x77 or 0x76)
- **Altitude Calculation**: Derived from pressure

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
     SEN-15219 Breakout
    (CCS811 + BME280)
```

**Connection Steps:**
1. Connect Qwiic cable from ESP32-S3 Qwiic port to SEN-15219 Qwiic port
2. Connect USB-C cable to ESP32-S3 for power and programming
3. Ensure both boards are powered (LED indicators should light up)

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/SparkFun_Environmental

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
#define ENABLE_WIFI 1  // 1=ON, 0=OFF
```

**I2C Addresses (if needed):**
```cpp
CCS811 ccs811(0x5B);  // Default 0x5B (can be 0x5A)
bme280.setI2CAddress(0x77);  // Default 0x77 (can be 0x76)
```

## 📊 Features

### Air Quality Monitoring (CCS811)
- **eCO2**: Equivalent CO2 concentration (400-8192 ppm)
- **TVOC**: Total Volatile Organic Compounds (0-1187 ppb)
- **Baseline Calibration**: Automatic baseline correction
- **Environmental Compensation**: Uses BME280 data for accuracy
- **Status Indicators**: Automatic quality level interpretation

### Environmental Monitoring (BME280)
- **Temperature**: High-precision temperature measurement (°C)
- **Humidity**: Relative humidity percentage (0-100%)
- **Pressure**: Barometric pressure (hPa/mBar)
- **Altitude**: Calculated altitude from pressure (meters)

### System Features
- **I2C Bus Scanning**: Automatic sensor detection
- **Sensor Cross-Calibration**: BME280 data improves CCS811 accuracy
- **Error Handling**: Continuous operation with sensor failures
- **WiFi Connectivity**: Optional network connection
- **Detailed Logging**: Comprehensive serial output with interpretations

## 📈 Data Interpretation

### CO2 Levels (ppm)
| Range | Level | Action |
|-------|-------|--------|
| < 400 | Outdoor air | Normal |
| 400-1000 | Good | No action needed |
| 1000-2000 | Acceptable | Consider ventilation |
| 2000-5000 | Poor | Ventilate immediately |
| > 5000 | Hazardous | Evacuate area |

### TVOC Levels (ppb)
| Range | Quality | Description |
|-------|---------|-------------|
| 0-220 | Excellent | Clean air |
| 220-660 | Good | Minor odors |
| 660-2200 | Moderate | Noticeable odors |
| 2200-5500 | Poor | Strong odors, ventilate |
| > 5500 | Unhealthy | Health concerns |

### Temperature Guidelines
- **18-21°C**: Cool comfort zone
- **21-24°C**: Optimal indoor temperature
- **24-27°C**: Warm comfort zone
- **> 27°C**: Too warm, cooling needed

### Humidity Guidelines
- **< 30%**: Too dry (respiratory issues)
- **30-50%**: Optimal range
- **50-70%**: Acceptable (may feel humid)
- **> 70%**: Too humid (mold risk)

## 🔍 Applications

### Indoor Air Quality (IAQ) Monitoring
- **Office Spaces**: Monitor CO2 buildup, ventilation needs
- **Homes**: Track air quality, VOC levels
- **Classrooms**: Ensure proper ventilation for students
- **Laboratories**: Monitor chemical vapors

### Intrusion Detection System (IDS)
- **Occupancy Detection**: CO2 increases with people present
- **Activity Monitoring**: TVOC spikes from chemicals/materials
- **Environmental Baseline**: Detect abnormal conditions
- **Access Control**: Track environmental changes in secure areas

### Health & Safety
- **Ventilation Control**: Automated HVAC based on CO2
- **Air Purifier Trigger**: Activate purifiers when TVOC high
- **Sick Building Syndrome**: Identify air quality issues
- **COVID-19 Prevention**: Monitor CO2 for ventilation adequacy

### Environmental Research
- **Climate Control**: Precise temperature/humidity tracking
- **Weather Station**: Barometric pressure monitoring
- **Altitude Measurement**: Pressure-based elevation
- **Long-term Trends**: Track environmental changes over time

## 🛠️ Troubleshooting

### CCS811 Issues

**"CCS811 NOT found"**
- Check Qwiic cable connection
- Verify I2C address (0x5B or 0x5A)
- Ensure sensor has power (3.3V)
- Try rescanning I2C bus

**High/Erratic CO2 or TVOC readings**
- Allow 20-minute warm-up period
- Wait 48 hours for baseline calibration
- Ensure good airflow around sensor
- Check for contamination on sensor

**Error codes**
- `0x01`: Invalid write to register
- `0x02`: Invalid read from register
- `0x04`: Invalid measurement mode
- `0x08`: Max resistance exceeded
- `0x10`: Heater current error
- `0x20`: Heater voltage error

### BME280 Issues

**"BME280 NOT found"**
- Try alternate address (0x76 or 0x77)
- Check Qwiic cable connection
- Verify I2C communication
- Test with I2C scanner

**Incorrect readings**
- Calibrate at known conditions
- Wait for sensor stabilization (2 minutes)
- Check for heat sources nearby
- Verify altitude setting for pressure

### General Issues

**No sensors detected**
- Verify Qwiic cable is properly seated
- Check for damaged cables/connectors
- Try different Qwiic cable
- Power cycle both boards

**Unstable readings**
- Add delays between sensor reads
- Reduce I2C clock speed (100kHz)
- Check for electromagnetic interference
- Ensure stable power supply

## ⚙️ Calibration

### CCS811 Baseline Calibration
The CCS811 automatically calibrates over 48 hours:
1. Power on in clean air environment
2. Leave running continuously for 48 hours
3. Sensor learns baseline (stored internally)
4. Baseline is saved in EEPROM

**Manual Baseline:**
```cpp
// Get current baseline after 24 hours
uint16_t baseline = ccs811.getBaseline();
Serial.println(baseline);

// Restore baseline on next boot
ccs811.setBaseline(baseline);
```

### BME280 Calibration
The BME280 has factory calibration (no user calibration needed).

**For altitude accuracy:**
```cpp
// Set reference altitude for your location
bme280.setReferencePressure(1013.25);  // Sea level pressure in hPa
```

## 📚 Additional Resources

### Documentation
- [SparkFun Thing Plus ESP32-S3](https://www.sparkfun.com/products/20168)
- [SEN-15219 Hookup Guide](https://learn.sparkfun.com/tutorials/sparkfun-environmental-combo-breakout-hookup-guide)
- [CCS811 Datasheet](https://cdn.sparkfun.com/assets/learn_tutorials/1/4/3/CCS811_Datasheet-DS000459.pdf)
- [BME280 Datasheet](https://cdn.sparkfun.com/assets/learn_tutorials/4/1/9/BST-BME280_DS001-10.pdf)

### Example Code
- [SparkFun CCS811 Examples](https://github.com/sparkfun/SparkFun_CCS811_Arduino_Library/tree/master/examples)
- [SparkFun BME280 Examples](https://github.com/sparkfun/SparkFun_BME280_Arduino_Library/tree/master/examples)

### Qwiic Ecosystem
- [Qwiic Connect System](https://www.sparkfun.com/qwiic)
- [Qwiic Cable Guide](https://learn.sparkfun.com/tutorials/qwiic-connect-system)

## 💡 Tips for Best Results

### For Accurate CO2/TVOC Readings:
1. **Initial Burn-in**: Run for 48 hours in clean air
2. **Placement**: Away from direct airflow, heat sources
3. **Calibration**: Let stabilize in fresh air periodically
4. **Consistency**: Keep sensor powered for baseline stability

### For Accurate Environmental Readings:
1. **Temperature**: Keep away from heat-generating components (ESP32)
2. **Humidity**: Avoid direct sunlight, moisture
3. **Pressure**: Stable mounting, avoid vibration
4. **All**: Allow 2-minute stabilization after power-on

### Power Consumption:
- **ESP32-S3 Active**: ~40-80mA
- **CCS811 Active**: ~30mA (heater on)
- **BME280 Active**: ~0.7mA
- **Total System**: ~70-110mA @ 3.3V

## 🔋 Power Options

SparkFun Thing Plus supports multiple power sources:
- **USB-C**: 5V via USB (recommended for development)
- **JST Connector**: Single-cell LiPo battery (3.7V)
- **Qwiic Port**: Can power small sensors (3.3V regulated)

## 📝 License

This project is part of the IDS Data Collection system.

## 👥 Contributing

Contributions welcome! Please test with actual environmental conditions before submitting pull requests.

## ⚠️ Important Notes

1. **CCS811 Warm-up**: First readings are unreliable. Wait 20 minutes for accurate data.
2. **Baseline Drift**: CCS811 baseline drifts over time. Keep powered for best results.
3. **TVOC Detection**: Most sensitive to alcohols, aldehydes, ketones, organic acids, amines, aromatic hydrocarbons.
4. **Not a Safety Device**: This sensor combo is for monitoring only, not for safety-critical applications.
5. **Altitude Affects CO2**: Higher altitudes have lower baseline CO2 levels.
