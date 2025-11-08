# Troubleshooting Guide

Comprehensive troubleshooting guide for IDS Data Collection projects.

## 🚨 Quick Diagnostics

### 1. Power Issues
**Symptoms**: No lights, no serial output, device not detected
- [ ] Check USB cable (must be data cable, not charge-only)
- [ ] Try different USB port
- [ ] Verify power LED on board
- [ ] Measure 3.3V on VCC pin

### 2. Upload Issues
**Symptoms**: "Device not found", upload fails
- [ ] Enter boot mode manually (BOOT + RESET buttons)
- [ ] Check drivers (CP210x, CH340, etc.)
- [ ] Verify correct board selection in platformio.ini
- [ ] Try lower upload speed (115200 instead of 460800)

### 3. Sensor Issues
**Symptoms**: -999.0 readings, "Failed to read" errors
- [ ] Check I2C connections (SDA/SCL)
- [ ] Verify sensor power (3.3V)
- [ ] Run I2C scanner to detect devices
- [ ] Check for loose STEMMA QT connections

## 🔍 Detailed Diagnostics

### Serial Monitor Debugging
```cpp
// Essential debug output to look for:
=== Starting MCP9808 Temperature Monitor ===
I2C initialized on pins SDA:3, SCL:4
Display initialized successfully
✓ Temperature: 24.50°C
```

### Common Error Messages
| Error Message | Cause | Solution |
|---------------|-------|----------|
| `Failed to write to MCP9808` | I2C connection issue | Check SDA/SCL wiring |
| `Display initialization failed` | SPI connection issue | Verify display pins |
| `WiFi connection failed` | Network issue | Check SSID/password |
| `Guru Meditation Error` | Code crash | Check for array bounds, null pointers |

## 🔌 Hardware Troubleshooting

### I2C Issues
```cpp
// I2C Scanner Code (add to setup() for testing)
void scanI2C() {
    Serial.println("Scanning I2C devices...");
    for (int addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.print("Device found at 0x");
            Serial.println(addr, HEX);
        }
    }
}
```

**Expected Results:**
- MCP9808: 0x18 (or 0x19)
- OLED Display: 0x3C or 0x3D

### SPI Display Issues
```cpp
// Display test pattern
void testDisplay() {
    tft.fillScreen(RED);   delay(1000);
    tft.fillScreen(GREEN); delay(1000);
    tft.fillScreen(BLUE);  delay(1000);
}
```

### Power Analysis
```cpp
// Check supply voltages
void checkPower() {
    float vcc = 3.3; // Measure with multimeter
    Serial.print("VCC: ");
    Serial.println(vcc);
    
    if (vcc < 3.1) Serial.println("⚠ Low voltage detected");
    if (vcc > 3.5) Serial.println("⚠ Overvoltage detected");
}
```

## 💻 Software Troubleshooting

### Compilation Errors
```bash
# Common PlatformIO issues and fixes

# Library not found
pio lib install "adafruit/Adafruit GFX Library"

# Board not recognized  
pio platform update espressif32

# Clean build
pio run -t clean
pio run

# Force library update
pio lib update
```

### Memory Issues
```cpp
// Check memory usage
void checkMemory() {
    Serial.print("Free heap: ");
    Serial.println(ESP.getFreeHeap());
    Serial.print("Total heap: ");
    Serial.println(ESP.getHeapSize());
    
    if (ESP.getFreeHeap() < 10000) {
        Serial.println("⚠ Low memory warning");
    }
}
```

### WiFi Debugging
```cpp
// Enhanced WiFi debugging
void debugWiFi() {
    Serial.print("WiFi Status: ");
    switch(WiFi.status()) {
        case WL_CONNECTED:
            Serial.println("Connected");
            break;
        case WL_NO_SSID_AVAIL:
            Serial.println("SSID not found");
            break;
        case WL_CONNECT_FAILED:
            Serial.println("Connection failed");
            break;
        case WL_WRONG_PASSWORD:
            Serial.println("Wrong password");
            break;
        default:
            Serial.println("Unknown status");
    }
}
```

## 🛠️ Tools and Utilities

### Built-in Diagnostics
```cpp
// System information
void printSystemInfo() {
    Serial.println("=== System Info ===");
    Serial.print("Chip model: ");
    Serial.println(ESP.getChipModel());
    Serial.print("Chip revision: ");
    Serial.println(ESP.getChipRevision());
    Serial.print("CPU frequency: ");
    Serial.print(ESP.getCpuFreqMHz());
    Serial.println(" MHz");
    Serial.print("Flash size: ");
    Serial.print(ESP.getFlashChipSize() / 1024 / 1024);
    Serial.println(" MB");
    Serial.print("Free heap: ");
    Serial.print(ESP.getFreeHeap());
    Serial.println(" bytes");
}
```

### Network Diagnostics
```cpp
// WiFi network scanner
void scanNetworks() {
    Serial.println("Scanning for networks...");
    int n = WiFi.scanNetworks();
    
    for (int i = 0; i < n; i++) {
        Serial.print(i + 1);
        Serial.print(": ");
        Serial.print(WiFi.SSID(i));
        Serial.print(" (");
        Serial.print(WiFi.RSSI(i));
        Serial.print(" dBm) ");
        Serial.println(WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "Open" : "Encrypted");
    }
}
```

## 🔧 Step-by-Step Troubleshooting

### Problem: Device Not Uploading
1. **Check Physical Connection**
   - Ensure USB cable is fully inserted
   - Try different USB cable (data cable required)
   - Test different computer USB port

2. **Driver Issues**
   ```bash
   # Windows: Install CP210x drivers from Silicon Labs
   # macOS: Usually works automatically
   # Linux: May need to add user to dialout group
   sudo usermod -a -G dialout $USER
   ```

3. **Manual Boot Mode**
   - Hold BOOT button
   - Press and release RESET button
   - Release BOOT button
   - Try upload immediately

4. **Configuration Check**
   ```ini
   [env:adafruit_feather_esp32s3_reversetft]
   platform = espressif32
   board = adafruit_feather_esp32s3_reversetft  ; Correct board?
   upload_speed = 115200                        ; Try slower speed
   ```

### Problem: Sensor Not Reading
1. **Physical Inspection**
   - Check STEMMA QT cable connections
   - Verify cable is not damaged
   - Ensure sensor is powered (LED indicator)

2. **I2C Testing**
   ```cpp
   // Add to setup() function
   Wire.beginTransmission(0x18);  // MCP9808 address
   byte error = Wire.endTransmission();
   
   if (error == 0) {
       Serial.println("✓ Sensor detected");
   } else {
       Serial.println("✗ Sensor not found");
   }
   ```

3. **Alternative Address**
   ```cpp
   // Try alternate I2C address
   #define MCP9808_ADDR 0x19  // Instead of 0x18
   ```

### Problem: Display Not Working
1. **Backlight Check**
   - Verify backlight pin connection (GPIO 45)
   - Check if screen is visible in bright light
   - Test backlight control:
   ```cpp
   digitalWrite(TFT_BACKLIGHT, HIGH);  // On
   delay(1000);
   digitalWrite(TFT_BACKLIGHT, LOW);   // Off
   ```

2. **Pin Verification**
   ```cpp
   // Check predefined pins match your board
   Serial.print("TFT_CS: ");   Serial.println(TFT_CS);
   Serial.print("TFT_DC: ");   Serial.println(TFT_DC);
   Serial.print("TFT_RST: ");  Serial.println(TFT_RST);
   ```

3. **Library Issues**
   ```bash
   # Reinstall display libraries
   pio lib uninstall "adafruit/Adafruit ST7735 and ST7789 Library"
   pio lib install "adafruit/Adafruit ST7735 and ST7789 Library"
   ```

## ⚠️ Known Issues

### ESP32-S3 Specific
- **USB-C Detection**: Some cables don't work reliably
- **Boot Mode**: May require manual entry more often
- **Power Consumption**: Higher than ESP32 classic

### Display Issues
- **Upside Down**: Change `tft.setRotation()` value
- **Wrong Colors**: Check RGB vs BGR setting
- **Flickering**: Verify power supply stability

### WiFi Problems  
- **Enterprise Networks**: Require additional configuration
- **5GHz Networks**: Not supported, use 2.4GHz only
- **Weak Signal**: ESP32 WiFi sensitivity varies by batch

## 📊 Performance Baselines

### Expected Values
| Component | Normal Range | Warning Level |
|-----------|--------------|---------------|
| MCP9808 Accuracy | ±0.25°C | ±1.0°C |
| I2C Speed | 100kHz | <50kHz |
| Display Refresh | <100ms | >500ms |
| WiFi Connection | <10s | >30s |
| Free Memory | >50KB | <10KB |

### Benchmark Tests
```cpp
// Performance testing code
void benchmarkSensor() {
    unsigned long start = millis();
    float temp = readMCP9808();
    unsigned long duration = millis() - start;
    
    Serial.print("Sensor read time: ");
    Serial.print(duration);
    Serial.println("ms");
    
    if (duration > 100) {
        Serial.println("⚠ Slow sensor response");
    }
}
```

## 🆘 Getting Help

### Information to Provide
When asking for help, include:
1. **Hardware setup**: Board type, sensors, connections
2. **Software version**: PlatformIO version, library versions
3. **Error messages**: Complete error text from serial monitor
4. **Steps taken**: What troubleshooting you've already tried
5. **Code changes**: Any modifications from original project

### Where to Get Help
- **PlatformIO Community**: https://community.platformio.org/
- **Adafruit Forums**: For hardware-specific issues
- **ESP32 Community**: For ESP32-specific problems
- **GitHub Issues**: For code-specific bugs

### Emergency Recovery
```cpp
// Factory reset code (if main code is corrupted)
void setup() {
    Serial.begin(115200);
    Serial.println("Emergency recovery mode");
    // Minimal code to verify board functionality
}

void loop() {
    Serial.println("Heartbeat");
    delay(1000);
}
```

## 🔄 Maintenance

### Regular Checks
- [ ] Monitor free memory usage
- [ ] Check connection stability
- [ ] Verify sensor calibration
- [ ] Update libraries periodically
- [ ] Clean dust from connectors

### Preventive Measures
- Use strain relief on cables
- Secure connections with heat shrink
- Regular backup of working configurations
- Document any modifications made
- Test after any changes

---

*For additional help, see project-specific README files or create an issue in the repository.*
