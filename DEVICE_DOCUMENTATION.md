# Wi-Fi Touch - Complete Device Documentation

## Device Overview

**Wi-Fi Touch** is a smart IoT device designed to share Wi-Fi credentials quickly and conveniently via NFC and QR Code.

### **Main Purpose:**
- Share Wi-Fi information via NFC tag
- Generate QR Code for Wi-Fi connection
- Manage network configuration via web interface
- Support multiple Wi-Fi security types

---

## Hardware Specifications

### **Microcontroller**
- **MCU**: ESP32 DOIT DevKit V1
- **Clock Speed**: 240MHz dual-core
- **Flash Memory**: 4MB
- **RAM**: 320KB SRAM
- **WiFi**: 802.11 b/g/n (2.4GHz)
- **Bluetooth**: Classic + BLE 4.2

### **Display Module**
- **Type**: OLED SSD1306
- **Size**: 128x64 pixels, 0.96 inch
- **Interface**: I2C
- **Address**: 0x3C
- **Connection**: 
  - SDA -> GPIO 21
  - SCL -> GPIO 22
  - VCC -> 3.3V
  - GND -> GND

### **NFC Module**
- **Chip**: PN532
- **Interface**: SPI
- **Frequency**: 13.56MHz
- **Standards**: ISO14443A/B, FeliCa
- **Range**: ~4cm
- **Connection**:
  - SS -> GPIO 5
  - MOSI -> GPIO 23 (SPI)
  - MISO -> GPIO 19 (SPI)
  - SCK -> GPIO 18 (SPI)
  - VCC -> 3.3V
  - GND -> GND

### **Input Controls**
- **Mode Button**: GPIO 32 (INPUT_PULLUP)
- **Reset Button**: GPIO 33 (INPUT_PULLUP)
- **Function**: Touch/tactile switches with debouncing

### **Power Requirements**
- **Voltage**: 5V via USB or 3.3V regulated
- **Current**: ~200-300mA (operating)
- **Standby**: ~50mA
- **NFC Active**: +100mA

---

## Software Architecture

### **Development Environment**
- **IDE**: PlatformIO with VS Code
- **Framework**: Arduino Core for ESP32
- **Language**: C++17
- **Build System**: PlatformIO

### **Key Libraries**
- **Adafruit_SSD1306**: OLED display control
- **PN532**: NFC communication
- **WiFi**: ESP32 WiFi management
- **Preferences**: Non-volatile storage
- **qrcodegen**: QR code generation
- **WiFiPayloadConverter**: Custom WiFi format converter

### **Memory Management**
- **PROGMEM**: HTML templates stored in flash
- **Heap**: Dynamic WiFi settings
- **Stack**: Local variables and function calls
- **EEPROM**: Persistent configuration storage

---

## Functional Features

### **1. NFC Wi-Fi Sharing**
```cpp
// Supported NFC Formats
- WFA WSC (Wi-Fi Simple Configuration)
- NDEF (NFC Data Exchange Format)
- MIME type: "application/vnd.wfa.wsc"
```

**Security Types Supported:**
- **Open Network**: No password required
- **WEP**: Legacy encryption (not recommended)
- **WPA/WPA2-Personal**: Modern WPA security
- **WPA3-Personal**: Latest security standard

### **2. QR Code Generation**
```cpp
// QR Code Formats
WIFI:S:[SSID];T:[Security];P:[Password];;

Examples:
- Open: WIFI:S:MyNetwork;T:nopass;;
- WPA2: WIFI:S:MyNetwork;T:WPA;P:password123;;
```

**QR Code Specifications:**
- **Error Correction**: Low level
- **Version**: Auto-detect (min-max range)
- **Encoding**: UTF-8
- **Display**: 128x64 OLED, scaled 2x

### **3. Web Configuration Interface**
- **Access Point Mode**: "Wi-Fi Touch" (password: 123456789)
- **IP Address**: 192.168.4.1
- **Features**:
  - Current settings display
  - WiFi configuration form
  - Security type selection
  - Real-time password field toggle
  - Responsive design

### **4. Display Modes**
- **Mode 0**: QR Code display
- **Mode 1**: WiFi information text display
- **Reset Mode**: Configuration instructions

---

## Pin Configuration

### **ESP32 GPIO Mapping**
| GPIO | Function | Direction | Type |
|------|----------|-----------|------|
| 21 | I2C SDA | I/O | OLED Display |
| 22 | I2C SCL | Output | OLED Display |
| 5 | SPI SS | Output | PN532 NFC |
| 18 | SPI SCK | Output | PN532 NFC |
| 19 | SPI MISO | Input | PN532 NFC |
| 23 | SPI MOSI | Output | PN532 NFC |
| 32 | Mode Button | Input | Pull-up |
| 33 | Reset Button | Input | Pull-up |

### **Power Distribution**
- **3.3V Rail**: ESP32, OLED, PN532
- **5V Input**: USB connector
- **Ground**: Common ground plane

---

## Operation Modes

### **Normal Operation Mode**
1. **Boot Sequence**:
   - Initialize I2C (SDA: GPIO21, SCL: GPIO22)
   - Initialize OLED display
   - Initialize PN532 NFC module
   - Load WiFi settings from preferences
   - Display QR code
 
2. **Mode Switching**:
   - Press Mode Button -> Toggle between QR code and WiFi info
   - Button debouncing: 50ms delay

### **Configuration Mode**
1. **Activation**: Press Reset Button
2. **Access Point**: Creates "Wi-Fi Touch" hotspot
3. **Web Interface**: http://192.168.4.1
4. **Configuration**: Update WiFi settings via web form
5. **Auto-Generation**: QR code and NFC data updated automatically

---

## Technical Specifications

### **Performance Metrics**
- **Boot Time**: ~2-3 seconds
- **QR Generation**: <500ms
- **NFC Write**: <1 second
- **Web Response**: <200ms
- **Button Response**: 50ms debounce

### **Memory Usage**
- **Flash**: 1,065,485 bytes (81.3% of 1.31MB)
- **RAM**: 52,540 bytes (16.0% of 320KB)
- **PROGMEM**: HTML templates (~2KB saved)

### **Network Specifications**
- **WiFi Standards**: 802.11 b/g/n
- **Frequency**: 2.4GHz
- **Security**: WPA/WPA2/WPA3 support
- **Range**: ~30-50m (typical indoor)

---

## Security Features

### **Input Validation**
```cpp
// SSID Length: 1-32 characters
// Password Length: 8-64 characters (for secured networks)
// URL Decoding: Comprehensive special character support
// Buffer Overflow Protection: All string operations checked
```

### **Network Security**
- **WPA3-Personal**: Latest encryption standard
- **WPA2-Personal**: Widely compatible
- **WEP**: Legacy support (not recommended)
- **Open**: No encryption (for public networks)

### **Code Security**
- **Input sanitization**: URL decoding with bounds checking
- **Memory protection**: Dynamic allocation with error handling
- **Buffer validation**: Size checks before string operations

---

## User Interface

### **OLED Display States**
1. **QR Code Mode**: Full-screen QR code
2. **Info Mode**: Text display with SSID, password, security type
3. **NFC Mode**: "Waiting for setup..." message
4. **Reset Mode**: Configuration instructions

### **Web Interface Features**
- **Current Settings**: Display active WiFi configuration
- **Update Form**: Input fields for new settings
- **Security Dropdown**: 5 security options
- **Save Button**: Instant configuration update
- **Responsive**: Mobile-friendly design

### **Button Controls**
- **Mode Button**: Cycle through display modes
- **Reset Button**: Enter configuration mode
- **Debouncing**: 50ms hardware debounce implementation

---

## File Structure

```
nfc_wifitouch_esp32/
├── src/
│   └── main.cpp                 # Main application code (714 lines)
├── lib/
│   ├── NDEF/                   # NFC Data Exchange Format library
│   ├── PN532/                  # NFC controller library
│   ├── PN532_SPI/              # SPI interface for PN532
│   ├── QR Code Gen/            # QR code generation library
│   └── WiFiPayloadConverter/   # Custom WiFi format converter
├── include/
│   └── README                  # Include directory info
├── test/
│   └── README                  # Test directory info
├── platformio.ini              # PlatformIO configuration
├── test_wifi_interface.html    # Web UI test file
├── TEST_GUIDE.md              # Testing instructions
├── OPTIMIZATION_REPORT.md     # Code optimization details
└── README_WiFi_Security.md    # Security feature documentation
```

---

## Development & Deployment

### **Build Process**
```bash
# Install PlatformIO
pip3 install platformio

# Build project
pio run

# Upload to device
pio run --target upload

# Monitor serial output
pio device monitor
```

### **Configuration**
```ini
[env:esp32doit-devkit-v1]
platform = espressif32
board = esp32doit-devkit-v1
framework = arduino
monitor_speed = 115200
upload_port = /dev/cu.usbserial-0001
```

### **Dependencies**
- **PN532**: mbed-seeed/PN532 @ 0.0.0+sha.85bfede025da
- **SSD1306**: adafruit/Adafruit SSD1306@^2.5.13
- **Built-in Libraries**: WiFi, Preferences, SPI, Wire

---

## Usage Workflow

### **Setup Phase**
1. Connect hardware components
2. Upload firmware via PlatformIO
3. Power on device
4. Press Reset button for configuration

### **Configuration Phase**
1. Connect to "Wi-Fi Touch" access point
2. Navigate to http://192.168.4.1
3. Enter WiFi credentials and security type
4. Click "Save & Generate"
5. Device auto-generates QR code and NFC data

### **Operation Phase**
1. **QR Code Sharing**: Show display to users for WiFi connection
2. **NFC Sharing**: Touch NFC-enabled device to tag
3. **Mode Switching**: Press Mode button to toggle displays

---

## Performance Characteristics

### **Response Times**
- **Button Press**: <50ms (with debouncing)
- **Display Update**: ~100ms
- **QR Generation**: 200-500ms (depending on complexity)
- **NFC Write**: 500-1000ms
- **Web Page Load**: <200ms
- **Configuration Save**: <100ms

### **Reliability Features**
- **Watchdog Timer**: ESP32 built-in
- **Error Recovery**: Automatic restart on critical errors
- **Data Persistence**: WiFi settings saved to flash
- **Input Validation**: Comprehensive error checking

---

## Network Compatibility

### **WiFi Standards**
- **802.11b**: 11 Mbps (legacy support)
- **802.11g**: 54 Mbps (common)
- **802.11n**: 150 Mbps (2.4GHz band)

### **Security Compatibility**
- **Open**: No password (public networks)
- **WEP**: 64/128-bit keys (legacy)
- **WPA-Personal**: TKIP encryption
- **WPA2-Personal**: AES encryption (recommended)
- **WPA3-Personal**: Enhanced security (latest)

### **Device Compatibility**
- **Android**: NFC + QR code support
- **iOS**: QR code support (NFC with iOS 11+)
- **Windows**: QR code support
- **Any WiFi device**: QR code universal compatibility

---

## Maintenance & Troubleshooting

### **Common Issues**
1. **NFC Not Working**: Check SPI connections, power supply
2. **Display Blank**: Verify I2C wiring, address configuration
3. **Web Interface Inaccessible**: Confirm AP mode activation
4. **WiFi Connection Failed**: Check credentials, security type

### **Diagnostic Features**
- **Serial Monitor**: Detailed logging at 115200 baud
- **LED Indicators**: Power status
- **Display Messages**: Real-time status updates
- **Error Recovery**: Automatic restart mechanisms

### **Update Process**
- **OTA Updates**: Potential future feature
- **USB Upload**: Via PlatformIO
- **Configuration Backup**: Export/import settings

---

## Technical Specifications Summary

| Category | Specification |
|----------|---------------|
| **MCU** | ESP32 DOIT DevKit V1, 240MHz, 4MB Flash, 320KB RAM |
| **Display** | SSD1306 OLED, 128x64, I2C interface |
| **NFC** | PN532, 13.56MHz, ISO14443A/B, SPI interface |
| **Power** | 5V USB input, 3.3V regulated, ~200-300mA |
| **Connectivity** | WiFi 802.11 b/g/n, Bluetooth 4.2 |
| **Storage** | Flash preferences, PROGMEM constants |
| **Interface** | 2 buttons, OLED display, NFC, WiFi AP |
| **Security** | WPA3/WPA2/WPA/WEP support, input validation |
| **Performance** | <1s NFC write, <500ms QR generation |

---

## Key Innovations

### **Smart UI Design**
- **Context-Aware**: Password field hides for open networks
- **Real-Time Feedback**: Instant QR format preview
- **Professional Styling**: Modern web interface

### **Optimized Code Architecture**
- **Modular Design**: Separated concerns, reusable functions
- **Memory Efficient**: PROGMEM usage, struct organization
- **Error Resilient**: Comprehensive validation and recovery

### **Universal Compatibility**
- **Cross-Platform**: Works with all major operating systems
- **Multi-Protocol**: NFC + QR code for maximum compatibility
- **Security Flexible**: Supports all common WiFi security types

**Wi-Fi Touch represents a complete IoT solution, combining professional hardware design with optimized software architecture to create a truly useful device in everyday life.**