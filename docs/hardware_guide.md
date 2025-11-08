# Hardware Setup Guide

Comprehensive hardware setup instructions for IDS Data Collection projects.

## 🔧 General Requirements

### Development Board
- **Recommended**: ESP32-S3 based boards
- **Alternative**: ESP32, ESP32-C3 (limited features)
- **Power**: USB-C preferred, micro-USB acceptable
- **Memory**: Minimum 4MB flash, 8MB recommended

### Tools Required
- **Screwdriver**: Phillips head (small)
- **Wire strippers**: For custom connections
- **Multimeter**: For troubleshooting
- **Breadboard**: For prototyping (optional)

## 📡 Communication Protocols

### I2C (Inter-Integrated Circuit)
**Best for**: Sensors, displays, EEPROMs
- **Pins**: SDA (data), SCL (clock)
- **Voltage**: 3.3V (ESP32 native)
- **Speed**: 100kHz (standard), 400kHz (fast)
- **Distance**: < 1 meter

### SPI (Serial Peripheral Interface)
**Best for**: High-speed displays, SD cards, sensors
- **Pins**: MOSI, MISO, CLK, CS
- **Speed**: Up to 80MHz
- **Distance**: < 10cm typically

### UART (Serial)
**Best for**: GPS modules, Bluetooth, debugging
- **Pins**: TX, RX
- **Speed**: 9600-115200 baud typically
- **Distance**: < 15 meters

## 🔌 Connector Types

### STEMMA QT / Qwiic
- **Type**: 4-pin JST SH connector
- **Pins**: VCC (3.3V), GND, SDA, SCL
- **Advantage**: No soldering required
- **Cable length**: Up to 1 meter

### Breadboard Jumpers
- **Male-to-Male**: Board to breadboard
- **Male-to-Female**: Board to components
- **Female-to-Female**: Component to component

### Screw Terminals
- **Use**: Permanent installations
- **Wire gauge**: 18-24 AWG recommended
- **Torque**: Hand-tight only

## ⚡ Power Considerations

### Voltage Levels
- **ESP32 Logic**: 3.3V
- **ESP32 Input Tolerance**: 3.6V maximum
- **USB Power**: 5V (regulated to 3.3V on board)
- **Battery**: 3.7V LiPo (recommended)

### Current Requirements
- **ESP32 Deep Sleep**: ~10μA
- **ESP32 WiFi Active**: ~80mA
- **TFT Display**: ~20-40mA
- **Sensors**: ~1-10mA typically

### Power Supply Sizing
```
Total = ESP32 + Display + Sensors + 20% margin
Example: 80mA + 30mA + 5mA + 23mA = 138mA minimum
```

## 🛡️ ESD Protection

### Handling Precautions
1. **Anti-static wrist strap**: When handling bare PCBs
2. **Grounded work surface**: Metal desk or ESD mat
3. **Humidity**: Maintain 40-60% relative humidity
4. **Storage**: Anti-static bags for long-term storage

### Environmental Considerations
- **Temperature**: 0°C to 50°C operating
- **Humidity**: 10-90% non-condensing
- **Vibration**: Secure mounting for mobile applications

## 🔍 Troubleshooting Tools

### Software Tools
- **Serial Monitor**: Built into PlatformIO
- **WiFi Scanner**: For network diagnostics
- **I2C Scanner**: Find device addresses
- **Logic Analyzer**: For protocol debugging

### Hardware Tools
- **Multimeter**: Voltage, continuity, current
- **Oscilloscope**: Signal analysis (advanced)
- **Logic Analyzer**: Digital signal capture
- **Function Generator**: Signal injection testing

## 📊 Pin Planning

### ESP32-S3 Pin Allocation
```
GPIO 0    - Boot mode (avoid for general use)
GPIO 1-2  - UART0 (Serial Monitor)
GPIO 3-4  - I2C (STEMMA QT)
GPIO 5-6  - Available for sensors
GPIO 7    - TFT CS (if using reverse TFT)
GPIO 8-9  - Available
GPIO 10   - Available
...
GPIO 45   - TFT Backlight (reverse TFT)
GPIO 46   - Boot button (avoid)
```

### I2C Address Map
```
0x18 - MCP9808 Temperature (default)
0x19 - MCP9808 Temperature (A0 high)
0x3C - OLED Display (128x64)
0x3D - OLED Display (alternate)
0x68 - RTC DS3231
0x76 - BME280 Environmental sensor
```

## 🔗 Common Connection Patterns

### Basic Sensor Connection
```
ESP32          Sensor
3.3V    ←→    VCC/V+
GND     ←→    GND/V-
GPIO_X  ←→    SDA (I2C data)
GPIO_Y  ←→    SCL (I2C clock)
```

### Display + Sensor Setup
```
ESP32     Display    Sensor
3.3V  ←→  VCC   ←→   VCC
GND   ←→  GND   ←→   GND
SDA   ←→  SDA   ←→   SDA  (shared I2C bus)
SCL   ←→  SCL   ←→   SCL  (shared I2C bus)
```

### Power Distribution
```
Power Source → ESP32 → Sensors
     ↓
   Decoupling capacitors (100nF ceramic + 10μF electrolytic)
```

## 📋 Pre-Installation Checklist

### Before Connecting
- [ ] Verify voltage compatibility (3.3V vs 5V)
- [ ] Check pinout diagrams
- [ ] Identify I2C addresses (avoid conflicts)
- [ ] Plan cable routing
- [ ] Prepare mounting strategy

### After Connection
- [ ] Visual inspection of connections
- [ ] Continuity test with multimeter
- [ ] Power-on test (check for smoke/heat)
- [ ] Serial monitor output verification
- [ ] I2C device scan

### Documentation
- [ ] Take photos of final setup
- [ ] Record pin assignments
- [ ] Note any modifications made
- [ ] Update project documentation

## 🚨 Safety Guidelines

### Electrical Safety
- Never exceed voltage ratings
- Use appropriate fuses/protection
- Avoid short circuits
- Disconnect power when making changes

### Component Safety
- Handle ICs by edges only
- Avoid static discharge
- Check polarity on capacitors/LEDs
- Verify pinouts before connection

### Workspace Safety
- Good lighting essential
- Organized work area
- Proper ventilation
- Fire extinguisher nearby (electronics rated)

---

*For project-specific hardware details, see individual project README files.*
