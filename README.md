# Wi-Fi Touch - Smart Wi-Fi Sharing Device

<div align="center">

![Wi-Fi Touch](https://img.shields.io/badge/Wi--Fi%20Touch-IoT%20Device-blue?style=for-the-badge)
![ESP32](https://img.shields.io/badge/ESP32-Microcontroller-red?style=for-the-badge)
![NFC](https://img.shields.io/badge/NFC-PN532-green?style=for-the-badge)
![QR Code](https://img.shields.io/badge/QR%20Code-Generator-orange?style=for-the-badge)

**Share Wi-Fi the smart way via NFC and QR Code**

[Features](#features) • [Quick Start](#quick-start) • [Documentation](#documentation) • [Hardware](#hardware) • [Software](#software)

</div>

---

## Overview

**Wi-Fi Touch** is a smart IoT device designed to share Wi-Fi credentials quickly and conveniently. By simply tapping NFC or scanning a QR code, users can connect to Wi-Fi instantly without manual entry.

### Key Features

- **NFC Wi-Fi Sharing** - Tap to connect instantly
- **QR Code Generation** - Compatible with all devices
- **Web Configuration** - Modern configuration interface
- **Multi-Security Support** - WPA3/WPA2/WEP/Open
- **OLED Display** - Intuitive display
- **Real-time Updates** - Real-time updates

---

## Features

### Core Functionality
- [x] **NFC Tag Emulation** - PN532 emulates NFC tag containing Wi-Fi credentials (WFA WSC)
- [x] **QR Code Display** - Generate and display QR code on OLED
- [x] **Web Interface** - Configure via web browser
- [x] **Multiple Security Types** - Support 5 security types
- [x] **Real-time Generation** - Automatically generate QR and NFC during configuration
- [x] **Persistent Storage** - Save settings to flash memory

### User Experience  
- [x] **Smart UI** - Show/hide password field automatically
- [x] **Button Controls** - 2 control buttons: Mode and Reset
- [x] **Visual Feedback** - OLED displays status
- [x] **Mobile Responsive** - Web interface optimized for mobile
- [x] **Professional Design** - Modern user interface

### Security & Reliability
- [x] **Input Validation** - Input data validation
- [x] **Error Handling** - Comprehensive error handling
- [x] **Button Debouncing** - Button debounce filtering
- [x] **Memory Protection** - Buffer overflow protection
- [x] **URL Decoding** - URL decoding for special characters

---

## Quick Start

### Requirements

**Hardware:**
- ESP32 DOIT DevKit V1
- OLED SSD1306 (128x64, I2C)
- PN532 NFC Module (SPI)
- 2x Tactile buttons
- Jumper wires + Breadboard

**Software:**
- PlatformIO IDE
- VS Code (recommended)
- ESP32 USB drivers

### Installation

1. **Clone Repository**
   ```bash
   git clone https://github.com/Vudinhphuc26/nfc_wifitouch_esp32.git
   cd nfc_wifitouch_esp32
   ```

2. **Install PlatformIO**
   ```bash
   pip3 install platformio
   ```

3. **Build & Upload**
   ```bash
   pio run --target upload
   ```

4. **Monitor Output**
   ```bash
   pio device monitor
   ```

### Basic Setup

1. **Hardware Assembly** - Follow [Hardware Guide](HARDWARE_GUIDE.md)
2. **Power On** - Connect ESP32 via USB
3. **Enter Config Mode** - Press Reset button
4. **Connect to WiFi** - Join "Wi-Fi Touch" network (password: 123456789)
5. **Configure** - Open http://192.168.4.1 in browser
6. **Save Settings** - Enter Wi-Fi credentials and save

---

## Documentation

### Complete Guides

| Document | Description |
|----------|-------------|
| [Device Documentation](DEVICE_DOCUMENTATION.md) | Complete device specifications |
| [Hardware Guide](HARDWARE_GUIDE.md) | Wiring, schematic, assembly |
| [Testing Guide](TEST_GUIDE.md) | Testing procedures |
| [Optimization Report](OPTIMIZATION_REPORT.md) | Code optimization details |
| [Security Features](README_WiFi_Security.md) | Security implementation |

### Quick References

<details>
<summary><b>Pin Mapping</b></summary>

| Component | ESP32 Pin | Function |
|-----------|-----------|----------|
| OLED SDA | GPIO 21 | I2C Data |
| OLED SCL | GPIO 22 | I2C Clock |
| PN532 SS | GPIO 5 | SPI Chip Select |
| PN532 SCK | GPIO 18 | SPI Clock |
| PN532 MISO | GPIO 19 | SPI Master In |
| PN532 MOSI | GPIO 23 | SPI Master Out |
| Mode Button | GPIO 32 | Input (Pull-up) |
| Reset Button | GPIO 33 | Input (Pull-up) |

</details>

<details>
<summary><b>Configuration</b></summary>

**Access Point Mode:**
- SSID: `Wi-Fi Touch`
- Password: `123456789`
- IP: `192.168.4.1`

**Supported Security Types:**
- Open (No password)
- WEP (Legacy)
- WPA/WPA2-Personal
- WPA3-Personal

</details>

---

## Hardware

### Components List

| Component | Model | Function | Interface |
|-----------|-------|----------|-----------|
| **MCU** | ESP32 DOIT DevKit V1 | Main processor | USB/Serial |
| **Display** | SSD1306 OLED 128x64 | Visual output | I2C (0x3C) |
| **NFC** | PN532 Breakout | NFC communication | SPI |
| **Buttons** | 6x6mm Tactile | User input | GPIO |

### Wiring Diagram

```
ESP32 DevKit V1 Connections:
┌─────────────────┐
│ GPIO 21 <- SDA  │ (OLED)
│ GPIO 22 <- SCL  │ (OLED)
│ GPIO 5  <- SS   │ (PN532)
│ GPIO 18 <- SCK  │ (PN532)
│ GPIO 19 <- MISO │ (PN532)
│ GPIO 23 <- MOSI │ (PN532)
│ GPIO 32 <- BTN  │ (Mode)
│ GPIO 33 <- BTN  │ (Reset)
│ 3.3V    <- VCC  │ (All modules)
│ GND     <- GND  │ (Common)
└─────────────────┘
```

### Power Requirements

- **Input**: 5V via USB
- **Consumption**: 200-300mA typical, 400-500mA peak
- **Standby**: ~50mA

---

## Software

### Architecture

```cpp
// Modern C++ Structure
struct WiFiSettings {
  String ssid;
  String password;
  String securityType;
};

// Modular Functions
- Hardware abstraction layer
- Web server with REST API
- NFC protocol handling
- QR code generation
- Configuration management
```

### Performance Metrics

| Metric | Value |
|--------|-------|
| **Flash Usage** | 81.3% (1,065,485 bytes) |
| **RAM Usage** | 16.0% (52,540 bytes) |
| **Boot Time** | 2-3 seconds |
| **QR Generation** | <500ms |
| **NFC Emulation** | Instant tag presence; read in <1s |
| **Web Response** | <200ms |

### Operation Modes

1. **Normal Mode** - Display QR code or Wi-Fi info
2. **Config Mode** - Web interface for settings
3. **NFC Mode** - Emulate Wi-Fi NDEF tag for tap-to-connect

---

## Usage

### Button Controls

- **Mode Button** (GPIO 32): Toggle display modes
- **Reset Button** (GPIO 33): Enter configuration mode

### Display Modes

- **Mode 0**: QR Code display
- **Mode 1**: Wi-Fi information text
- **Config**: Setup instructions

### Web Interface

1. Press Reset button to activate AP mode
2. Connect to "Wi-Fi Touch" network
3. Navigate to http://192.168.4.1
4. Configure Wi-Fi settings
5. Save & Generate automatically

---

## Testing

### Test Interface

Open `test_wifi_interface.html` in browser for UI testing without hardware:

```bash
open test_wifi_interface.html
```

### Hardware Testing

1. **I2C Test** - Verify OLED communication
2. **SPI Test** - Check PN532 connectivity  
3. **Button Test** - Confirm input response
4. **WiFi Test** - Validate AP mode
5. **End-to-End** - Complete workflow test

### Debug Output

Monitor serial at 115200 baud for detailed logging:
```bash
pio device monitor
```

---

## Development

### Build System

```bash
# Development workflow
pio run                    # Build
pio run --target upload    # Upload
pio device monitor         # Debug
pio run --target clean     # Clean build
```

### Project Structure

```
nfc_wifitouch_esp32/
├── src/main.cpp              # Main application (714 lines)
├── lib/                      # Custom libraries
│   ├── PN532/               # NFC controller
│   ├── NDEF/                # NFC data format
│   └── WiFiPayloadConverter/ # WiFi format converter
├── platformio.ini           # Build configuration
├── *.md                     # Documentation
└── test_wifi_interface.html # Test interface
```

### Contributing

1. Fork the repository
2. Create feature branch
3. Make changes with tests
4. Update documentation
5. Submit pull request

---

## Roadmap

### Planned Features

- [ ] **WiFi Network Scanning** - Auto-populate available networks
- [ ] **OTA Updates** - Remote firmware updates
- [ ] **Configuration Backup** - Export/import settings
- [ ] **Mobile App** - Dedicated smartphone app
- [ ] **Multiple Profiles** - Store multiple Wi-Fi configs
- [ ] **Usage Analytics** - Connection statistics
- [ ] **Custom Branding** - Personalized interface

### Future Enhancements

- [ ] **Bluetooth Integration** - Alternative sharing method
- [ ] **Voice Control** - Voice-activated configuration
- [ ] **IoT Dashboard** - Remote monitoring
- [ ] **Enterprise Features** - RADIUS, certificate support
- [ ] **Mesh Networking** - Multi-device coordination

---

## Support

### Getting Help

- **Issues**: GitHub Issues for bug reports
- **Discussions**: GitHub Discussions for questions
- **Documentation**: Complete guides in `/docs`
- **Hardware**: Wiring diagrams and schematics

### Bug Reports

Please include:
- Hardware configuration
- Software version
- Steps to reproduce
- Serial monitor output
- Expected vs actual behavior

---

## License

This project is open-source. See LICENSE file for details.

---

## Acknowledgments

### Libraries Used

- **Adafruit SSD1306** - OLED display driver
- **PN532** - NFC communication library
- **qrcodegen** - QR code generation
- **ESP32 Arduino Core** - ESP32 framework

### Special Thanks

- ESP32 community for extensive documentation
- Adafruit for excellent hardware libraries
- NFC Forum for protocol specifications
- PlatformIO team for excellent development tools

---

<div align="center">

**Made for the maker community**

[![GitHub stars](https://img.shields.io/github/stars/Vudinhphuc26/nfc_wifitouch_esp32?style=social)](https://github.com/Vudinhphuc26/nfc_wifitouch_esp32)
[![GitHub forks](https://img.shields.io/github/forks/Vudinhphuc26/nfc_wifitouch_esp32?style=social)](https://github.com/Vudinhphuc26/nfc_wifitouch_esp32)

**Share your Wi-Fi the smart way!**

</div>