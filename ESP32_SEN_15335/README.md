# SparkFun_PIR_7 - Passive Infrared Motion Detection

Real-time motion detection system using SparkFun Thing Plus ESP32-S3 and SEN-15335 (Qwiic PIR - 1m) for intrusion detection and occupancy monitoring applications.

## 🎯 Project Overview

This project uses the EKMC4607112K PIR (Passive Infrared) sensor to detect human motion within a 1-meter range. The sensor detects changes in infrared radiation caused by moving warm bodies, making it ideal for security systems, automatic lighting, occupancy detection, and energy management.

## 🔧 Hardware Requirements

### Main Components
- **SparkFun Thing Plus - ESP32-S3** (DEV-20168)
- **SparkFun Qwiic PIR - 1m (EKMC4607112K)** (SEN-15335)
- **Qwiic Cable** (4-pin JST SH) - PRT-14427
- **USB-C Cable** (for programming and power)

### Board Specifications
- **MCU**: ESP32-S3-WROOM-1 (Dual-core Xtensa LX7)
- **RAM**: 512KB SRAM + 2MB PSRAM
- **Flash**: 8MB
- **Qwiic Connector**: Built-in I2C connector
- **USB**: Native USB (CDC serial)

### Sensor Specifications - SEN-15335 (EKMC4607112K)

**PIR Motion Sensor**
- **Detection Range**: Up to 1 meter (3.3 feet)
- **Detection Angle**: 70° cone
- **Technology**: Passive Infrared (pyroelectric)
- **Detection Type**: Moving warm bodies (humans/animals)
- **Response Time**: < 1 second
- **Warm-up Time**: 30 seconds (recommended)

**Technical Details**
- **Interface**: I2C (address: 0x12)
- **Supply Voltage**: 3.3V
- **Power Consumption**: ~170µA active
- **Operating Temperature**: -20°C to +60°C
- **Debounce Time**: Adjustable (0.5 to 127.5 seconds)
- **Digital Output**: Event-based detection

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
    SEN-15335 (Qwiic PIR)
     (Motion Sensor)
```

**Connection Steps:**
1. Connect Qwiic cable from ESP32-S3 to PIR sensor
2. Connect USB-C cable to ESP32-S3
3. Mount sensor with clear field of view
4. Wait 30 seconds for sensor warm-up

### 2. Software Setup
```bash
# Clone the repository
git clone <your-repo-url>
cd IDS_Data_Collection/SparkFun_PIR_7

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

**Debounce Time:**
```cpp
pir.setDebounceTime(2);  // 2 x 0.5s = 1 second
// Range: 1-255 (units of 0.5 seconds)
```

**Detection Debounce:**
```cpp
#define DEBOUNCE_TIME 1000  // Minimum time between detections (ms)
```

## 📊 Features

### Motion Detection
- **Real-time Detection**: Instant notification when motion occurs
- **Event Counting**: Tracks total number of detections
- **Time Stamping**: Records when each detection occurs
- **Detection Rate**: Calculates events per minute
- **Session Statistics**: Summarizes activity over time

### Smart Features
- **30-Second Warm-up**: Automatic stabilization period
- **Debounce Control**: Prevents false triggers
- **Event Logging**: Detailed motion event information
- **Status Monitoring**: Periodic system status reports
- **Statistics Tracking**: Average rates and intervals

### System Features
- **Continuous Monitoring**: Always watching for motion
- **Low Power**: Microcontroller-based with sleep modes
- **WiFi Connectivity**: Optional network connection
- **I2C Auto-Detection**: Automatic sensor discovery
- **Detailed Logging**: Comprehensive serial output

## 📈 Applications

### Security & Intrusion Detection
- **Perimeter Security**: Detect intruders in protected areas
- **Room Monitoring**: Secure individual rooms or zones
- **Entry Detection**: Monitor doorways and entrances
- **After-Hours Surveillance**: Detect unauthorized access

### Home Automation
- **Automatic Lighting**: Turn on lights when motion detected
- **Smart HVAC**: Adjust temperature based on occupancy
- **Energy Saving**: Power down unused areas
- **Welcome Systems**: Greet people entering rooms

### Occupancy Monitoring
- **Room Occupancy**: Track if spaces are in use
- **Building Management**: Monitor facility usage
- **Desk Utilization**: Hot-desking systems
- **Meeting Room Status**: Automatic availability updates

### Access Control
- **Presence Verification**: Confirm people in secure areas
- **Automatic Doors**: Touchless door opening
- **Visitor Detection**: Alert when people arrive
- **Tailgating Prevention**: Detect multiple entries

## 🔍 Understanding PIR Detection

### How PIR Sensors Work
1. **Infrared Detection**: Measures IR radiation (heat)
2. **Dual Element**: Two sensors detect differential changes
3. **Fresnel Lens**: Focuses IR onto sensor elements
4. **Motion Detection**: Triggers when IR pattern changes
5. **Digital Output**: Sends event via I2C

### What Triggers PIR Sensors
✅ **Will Detect:**
- Humans walking/moving
- Animals (cats, dogs, etc.)
- Any warm moving object
- Movement across detection field

❌ **Won't Detect:**
- Stationary objects (even if warm)
- Very slow motion
- Objects behind walls/barriers
- Room temperature objects

### Detection Zone
```
       [PIR Sensor]
           /|\
          / | \
         /  |  \
        /   |   \ 70° cone
       /    |    \
      /     |     \
     /      |      \
    /       |       \
   /_____1 meter_____\
```

## 🛠️ Troubleshooting

### Sensor Not Detected
- Check Qwiic cable connection
- Verify I2C address (0x12)
- Ensure power supply is stable
- Try I2C bus scan

### No Motion Detection
- Wait full 30 seconds for warm-up
- Check sensor has clear view (remove obstructions)
- Verify Fresnel lens is clean
- Move across sensor (not toward it)
- Increase detection range by repositioning

### False Detections
- Increase debounce time
- Shield from heat sources (heaters, sunlight)
- Avoid high-traffic areas
- Mount away from air vents/fans
- Check for moving curtains/plants

### Erratic Behavior
- Allow longer warm-up time (60 seconds)
- Check for temperature fluctuations
- Ensure stable power supply
- Shield from electromagnetic interference
- Verify mounting is secure

### Missed Detections
- Reduce debounce time
- Ensure motion crosses detection field
- Check detection angle/range
- Clean sensor lens
- Verify firmware version

## ⚙️ Calibration & Optimization

### Debounce Time Selection
```cpp
// Quick response (security)
pir.setDebounceTime(1);  // 0.5 seconds

// Balanced (general use)
pir.setDebounceTime(2);  // 1 second

// Longer delay (reduce false triggers)
pir.setDebounceTime(4);  // 2 seconds

// Maximum delay
pir.setDebounceTime(10); // 5 seconds
```

### Optimal Mounting
1. **Height**: 2-2.5 meters (6-8 feet) for best coverage
2. **Angle**: Parallel to expected motion direction
3. **Location**: Corner mounting covers more area
4. **Avoid**: Direct sunlight, heat sources, air vents
5. **Clear View**: Remove obstructions in detection cone

### Detection Range Testing
```
Test distances:
- 0.5m (1.6 ft): Should detect easily
- 1.0m (3.3 ft): Maximum reliable range
- 1.5m (4.9 ft): May detect (less reliable)
```

## 📚 Additional Resources

### Documentation
- [SparkFun Thing Plus ESP32-S3](https://www.sparkfun.com/products/20168)
- [SEN-15335 Hookup Guide](https://learn.sparkfun.com/tutorials/qwiic-pir-hookup-guide)
- [EKMC4607112K Datasheet](https://industrial.panasonic.com/cdbs/www-data/pdf/ADD8000/ADD8000C10.pdf)

### Example Code
- [SparkFun Qwiic PIR Library](https://github.com/sparkfun/SparkFun_Qwiic_PIR_Arduino_Library)
- [Library Examples](https://github.com/sparkfun/SparkFun_Qwiic_PIR_Arduino_Library/tree/master/examples)

### Related Sensors
- SEN-14349: SparkFun PIR Motion Sensor (digital output)
- SEN-13285: PIR Motion Sensor (analog output)
- VCNL4040: Proximity sensor (non-PIR alternative)

## 💡 Tips for Best Results

### Maximize Detection
1. **Mount at correct height** (2-2.5m)
2. **Orient toward expected motion** (crossing, not approaching)
3. **Keep lens clean** (dust affects performance)
4. **Stable environment** (avoid temperature swings)
5. **Clear field of view** (remove obstacles)

### Reduce False Positives
1. **Increase debounce time**
2. **Shield from heat sources**
3. **Avoid air movement areas**
4. **Use in stable temperature environments**
5. **Mount on solid surface** (reduce vibrations)

### Power Optimization
- Use longer debounce times (reduces I2C traffic)
- ESP32 deep sleep between checks (for battery operation)
- Disable WiFi when not needed
- Lower I2C clock speed (100kHz sufficient)

## 🔋 Power Consumption

| Component | Current | Notes |
|-----------|---------|-------|
| PIR Sensor Active | 170µA | Continuous monitoring |
| ESP32-S3 Active | ~40-80mA | Normal operation |
| ESP32-S3 Light Sleep | ~1-2mA | WiFi off, CPU reduced |
| ESP32-S3 Deep Sleep | ~10µA | Wake on timer/interrupt |

**Total Active**: ~40-80mA  
**Battery Life**: Depends on capacity and duty cycle

## 📝 Detection Patterns

### Typical Use Cases

**Security System:**
```
- Entry detection: Place at door height
- Perimeter: Multiple sensors for coverage
- Alert: Immediate notification on detection
```

**Automatic Lighting:**
```
- Mount overhead: Detect entry to room
- Debounce: 1 second (quick response)
- Action: Turn lights on for 5 minutes
```

**Occupancy Tracking:**
```
- Entrance/exit pair: Count people in/out
- Debounce: 2 seconds (prevent double-counting)
- Log: Track room usage over time
```

## ⚠️ Important Notes

1. **Warm-up Required**: Always allow 30 seconds for stabilization
2. **Motion Type**: Detects crossing motion better than approaching
3. **Temperature Sensitive**: Performance affected by ambient temperature
4. **Not Distance Measuring**: Only detects presence, not distance
5. **Human Detection**: Optimized for human body temperature
6. **Line of Sight**: Cannot detect through walls or barriers
7. **Passive Sensor**: Doesn't emit anything, only receives IR

## 🎓 Technical Details

### PIR Technology
- **Pyroelectric Effect**: Generates voltage from temperature changes
- **Dual Element**: Differential detection reduces false triggers
- **Fresnel Lens**: Creates multiple detection zones
- **Signal Processing**: ATtiny microcontroller on-board
- **Digital Interface**: I2C for easy integration

### Detection Characteristics
- **Sensitivity**: Adjusted by lens and electronics (factory set)
- **Field of View**: 70° cone (fixed by lens)
- **Range**: 1 meter optimal (hardware limited)
- **Response**: < 1 second typical
- **Recovery**: ~2 seconds between events (with debounce)

## 📊 Performance Metrics

Typical values in controlled environment:
- **Detection Rate**: > 95% at 1 meter
- **False Positive Rate**: < 1% with 1s debounce
- **Response Time**: 0.5-1 seconds
- **Effective Range**: 0.5-1.5 meters
- **Power Consumption**: 170µA continuous

## 📝 License

This project is part of the IDS Data Collection system.

## 👥 Contributing

Contributions welcome! Please test in various environmental conditions before submitting pull requests.
