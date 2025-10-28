# WiFi Configuration Guide

Complete guide for setting up WiFi connectivity across IDS Data Collection projects.

## 🌐 WiFi Overview

### Supported Networks
- **2.4GHz**: All projects support (required)
- **5GHz**: Not supported by ESP32
- **Security**: WPA2-PSK, WPA3-PSK
- **Hidden Networks**: Supported with SSID specification

### Connection Philosophy
- **Local-First**: WiFi used for status, not data transmission
- **Limited Retries**: Prevents infinite connection loops
- **No Auto-Reconnect**: Avoids interference with main functionality
- **Optional**: All projects work without WiFi

## ⚙️ Basic Configuration

### 1. Enable WiFi in Code
```cpp
#define ENABLE_WIFI 1    // 1 = Enable, 0 = Disable
```

### 2. Set Network Credentials
```cpp
const char* ssid = "Your_Network_Name";
const char* password = "Your_Password";
```

### 3. Connection Behavior
```cpp
// Current implementation (2 attempts only)
for (int try_count = 1; try_count <= 2; try_count++) {
    WiFi.begin(ssid, password);
    // 5 second timeout per attempt
}
```

## 🏠 Home Network Setup

### Router Configuration
**Recommended Settings:**
- **Channel Width**: 20MHz (better range)
- **Channel**: 1, 6, or 11 (avoid interference)
- **Security**: WPA2-PSK (minimum) or WPA3-PSK
- **DHCP**: Enabled (automatic IP assignment)

### Network Information Needed
```cpp
// Basic - Required
const char* ssid = "HomeNetwork";
const char* password = "SecurePassword123";

// Advanced - Optional  
IPAddress local_IP(192, 168, 1, 100);    // Static IP
IPAddress gateway(192, 168, 1, 1);       // Router IP
IPAddress subnet(255, 255, 255, 0);      // Subnet mask
```

## 🏢 Enterprise Networks

### WPA2-Enterprise (802.1X)
**Note**: Requires additional configuration not covered in basic projects.

```cpp
// Enterprise example (advanced)
WiFi.begin(ssid);
WiFi.setHostname("ESP32-Sensor-01");
// Additional enterprise auth code needed
```

### Guest Networks
**Recommended**: Use guest networks when available
- Isolates IoT devices from main network
- Often has simpler authentication
- Reduces security risk

## 📡 Connection Troubleshooting

### Signal Strength
```cpp
// Check signal strength
int32_t rssi = WiFi.RSSI();
Serial.print("Signal strength: ");
Serial.print(rssi);
Serial.println(" dBm");

// Signal quality guide:
// > -30 dBm: Excellent
// -30 to -50 dBm: Good
// -50 to -70 dBm: Fair
// -70 to -90 dBm: Weak
// < -90 dBm: Very weak
```

### Common Issues & Solutions

#### "Connection Failed"
- **Check SSID spelling**: Case-sensitive
- **Verify password**: Check for typos
- **Network availability**: Ensure router is on
- **Distance**: Move closer to router

#### "Timeout"
- **Weak signal**: Check RSSI value
- **Router overload**: Too many devices connected
- **Channel congestion**: Change router channel
- **Interference**: Move away from microwaves, etc.

#### "DHCP Failed"
- **Router DHCP**: Enable DHCP on router
- **IP pool full**: Increase DHCP range
- **MAC filtering**: Add ESP32 MAC to allowed list
- **Static IP**: Use manual IP configuration

### Debug Output Interpretation
```
🔗 Trying WiFi connection (2 attempts only): MyNetwork
Attempt 1/2: ..........
Attempt 2/2: ..... Failed
✗ WiFi connection failed after 2 attempts - giving up
```

## 🔒 Security Best Practices

### Network Security
- **Strong Password**: 12+ characters, mixed case, numbers, symbols
- **WPA3**: Use when available (newer routers)
- **Guest Network**: Isolate IoT devices
- **Firmware Updates**: Keep router firmware current

### Device Security
- **Change Default Credentials**: Don't use default WiFi passwords
- **Unique Names**: Use descriptive, unique SSIDs
- **Hidden Networks**: Consider hiding SSID (security through obscurity)
- **MAC Filtering**: Whitelist known devices (optional)

### Code Security
```cpp
// DON'T hardcode credentials in production
const char* ssid = "MyNetwork";         // Visible in code
const char* password = "MyPassword";     // Security risk

// BETTER: Use configuration file or EEPROM
// (Implementation depends on project requirements)
```

## 🌍 Multi-Network Support

### Network Priority
```cpp
// Example: Multiple network support
struct WiFiCredentials {
    const char* ssid;
    const char* password;
};

WiFiCredentials networks[] = {
    {"HomeNetwork", "HomePassword"},
    {"WorkNetwork", "WorkPassword"},
    {"MobileHotspot", "HotspotPassword"}
};
```

### Travel Configuration
```cpp
// Hotel/Travel networks
const char* travel_ssid = "Hotel_Guest";
const char* travel_password = "";  // Open network
```

## 📊 Network Monitoring

### Connection Status Reporting
```cpp
void checkWiFiStatus() {
    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("📶 Connected | RSSI: ");
        Serial.print(WiFi.RSSI());
        Serial.print(" dBm | IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("📶 Disconnected");
    }
}
```

### Network Information
```cpp
void printNetworkInfo() {
    Serial.println("=== Network Info ===");
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("Gateway: ");
    Serial.println(WiFi.gatewayIP());
    Serial.print("Subnet: ");
    Serial.println(WiFi.subnetMask());
    Serial.print("DNS 1: ");
    Serial.println(WiFi.dnsIP(0));
    Serial.print("MAC: ");
    Serial.println(WiFi.macAddress());
}
```

## ⚡ Power Optimization

### WiFi Power Management
```cpp
// Reduce power consumption
WiFi.setSleep(true);           // Enable WiFi sleep
WiFi.setTxPower(WIFI_POWER_11dBm); // Reduce TX power

// For battery applications
WiFi.mode(WIFI_OFF);          // Turn off WiFi completely
```

### Connection Optimization
```cpp
// Faster connections
WiFi.setAutoReconnect(false);  // Prevent auto-reconnect
WiFi.persistent(false);        // Don't store in flash
WiFi.mode(WIFI_STA);          // Station mode only
```

## 🛠️ Advanced Configuration

### Static IP Configuration
```cpp
void setupStaticIP() {
    IPAddress local_IP(192, 168, 1, 100);
    IPAddress gateway(192, 168, 1, 1);
    IPAddress subnet(255, 255, 255, 0);
    IPAddress primaryDNS(8, 8, 8, 8);
    IPAddress secondaryDNS(8, 8, 4, 4);
    
    if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
        Serial.println("Static IP configuration failed");
    }
}
```

### Hostname Configuration
```cpp
void setupHostname() {
    String hostname = "ESP32-Temp-" + String(ESP.getEfuseMac(), HEX);
    WiFi.setHostname(hostname.c_str());
}
```

## 📋 Configuration Checklist

### Before First Connection
- [ ] Verify network name (SSID) spelling
- [ ] Confirm password accuracy
- [ ] Check 2.4GHz availability
- [ ] Ensure router is powered on
- [ ] Position device within range

### After Configuration
- [ ] Test connection with serial monitor
- [ ] Verify IP address assignment
- [ ] Check signal strength (RSSI)
- [ ] Test network functionality
- [ ] Document working configuration

### Troubleshooting Steps
1. [ ] Enable serial debugging
2. [ ] Check basic connectivity (ping router)
3. [ ] Verify DHCP assignment
4. [ ] Test from multiple locations
5. [ ] Try different networks if available

## 🔄 Migration Between Networks

### Changing Networks
1. Update SSID and password in code
2. Compile and upload new firmware
3. Monitor serial output for connection status
4. Verify new IP assignment

### Temporary Networks
```cpp
// Quick network change without re-uploading
// (Requires additional web interface - advanced topic)
```

## 📞 Getting Help

### Information to Collect
- Router make/model
- Network security type (WPA2/WPA3)
- ESP32 board variant
- Serial monitor output
- Signal strength readings

### Common Router Admin Pages
- **Linksys**: http://192.168.1.1
- **Netgear**: http://192.168.0.1  
- **TP-Link**: http://192.168.0.1
- **ASUS**: http://192.168.1.1

---

*For project-specific WiFi implementations, see individual project README files.*
