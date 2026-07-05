# Wi-Fi Touch - Hardware Wiring & Schematic

## Component List

### **Main Components**
| Component | Model | Quantity | Function |
|-----------|-------|----------|----------|
| Microcontroller | ESP32 DOIT DevKit V1 | 1 | Main processor |
| OLED Display | SSD1306 128x64 | 1 | Visual output |
| NFC Module | PN532 Breakout | 1 | NFC communication |
| Tactile Switch | 6x6mm | 2 | Mode & Reset buttons |
| Resistors | 10kΩ | 2 | Pull-up resistors (optional) |
| Jumper Wires | Various | ~15 | Connections |
| Breadboard/PCB | Half-size | 1 | Prototyping platform |

---

## Wiring Connections

### **ESP32 DOIT DevKit V1 Pinout**
```
                    ESP32 DOIT DevKit V1
                    ┌─────────────────────┐
                    │  ▫ EN        D23 ▫  │ ← MOSI (PN532)
                    │  ▫ VP        D22 ▫  │ ← SCL (OLED)
                    │  ▫ VN        TX0 ▫  │
                    │  ▫ D34       RX0 ▫  │
                    │  ▫ D35       D21 ▫  │ ← SDA (OLED)
                    │  ▫ D32       D19 ▫  │ ← MISO (PN532)
Mode Button    →    │  ▫ D33       D18 ▫  │ ← SCK (PN532)
Reset Button   →    │  ▫ D25       D5  ▫  │ ← SS (PN532)
                    │  ▫ D26       TX2 ▫  │
                    │  ▫ D27       RX2 ▫  │
                    │  ▫ D14       D4  ▫  │
                    │  ▫ D12       D2  ▫  │
                    │  ▫ D13       D15 ▫  │
                    │  ▫ GND       GND ▫  │ ← Common Ground
                    │  ▫ VIN       3V3 ▫  │ ← Power Supply
                    └─────────────────────┘
```

### **OLED SSD1306 (I2C)**
```
OLED SSD1306    ESP32 DevKit V1
┌─────────┐     ┌──────────┐
│ VCC     │ ←→  │ 3.3V     │
│ GND     │ ←→  │ GND      │
│ SCL     │ ←→  │ GPIO 22  │
│ SDA     │ ←→  │ GPIO 21  │
└─────────┘     └──────────┘
```

### **PN532 NFC Module (SPI)**
```
PN532 Module    ESP32 DevKit V1
┌─────────┐     ┌──────────┐
│ VCC     │ ←→  │ 3.3V     │
│ GND     │ ←→  │ GND      │
│ SCK     │ ←→  │ GPIO 18  │
│ MISO    │ ←→  │ GPIO 19  │
│ MOSI    │ ←→  │ GPIO 23  │
│ SS      │ ←→  │ GPIO 5   │
└─────────┘     └──────────┘

Note: Set PN532 to SPI mode via onboard switches
```

### **Button Connections**
```
Mode Button (GPIO 32)
┌─────────┐     ┌──────────┐
│ Button  │     │ ESP32    │
│ Pin 1   │ ←→  │ GPIO 32  │
│ Pin 2   │ ←→  │ GND      │
└─────────┘     └──────────┘

Reset Button (GPIO 33)
┌─────────┐     ┌──────────┐
│ Button  │     │ ESP32    │
│ Pin 1   │ ←→  │ GPIO 33  │
│ Pin 2   │ ←→  │ GND      │
└─────────┘     └──────────┘

Note: ESP32 internal pull-up resistors are used (INPUT_PULLUP)
```

---

## Detailed Connection Table

| Component | Pin | ESP32 GPIO | Function | Notes |
|-----------|-----|------------|----------|-------|
| **OLED SSD1306** | VCC | 3.3V | Power | 3.3V regulated |
| | GND | GND | Ground | Common ground |
| | SCL | GPIO 22 | I2C Clock | 400kHz max |
| | SDA | GPIO 21 | I2C Data | Bidirectional |
| **PN532 NFC** | VCC | 3.3V | Power | 3.3V regulated |
| | GND | GND | Ground | Common ground |
| | SCK | GPIO 18 | SPI Clock | SPI bus |
| | MISO | GPIO 19 | Master In | SPI bus |
| | MOSI | GPIO 23 | Master Out | SPI bus |
| | SS | GPIO 5 | Slave Select | Chip select |
| **Mode Button** | Pin 1 | GPIO 32 | Input | Pull-up enabled |
| | Pin 2 | GND | Ground | Common ground |
| **Reset Button** | Pin 1 | GPIO 33 | Input | Pull-up enabled |
| | Pin 2 | GND | Ground | Common ground |

---

## Power Distribution

### **Power Requirements**
```
Total System Power Consumption:
┌─────────────────┬───────────┬─────────────┐
│ Component       │ Voltage   │ Current     │
├─────────────────┼───────────┼─────────────┤
│ ESP32 (Active)  │ 3.3V      │ 160-240mA   │
│ ESP32 (WiFi TX) │ 3.3V      │ +170mA      │
│ OLED SSD1306    │ 3.3V      │ 10-20mA     │
│ PN532 (Idle)    │ 3.3V      │ 10-15mA     │
│ PN532 (Active)  │ 3.3V      │ 80-150mA    │
├─────────────────┼───────────┼─────────────┤
│ Total (Typical) │ 5V USB    │ 200-300mA   │
│ Total (Peak)    │ 5V USB    │ 400-500mA   │
└─────────────────┴───────────┴─────────────┘
```

### **Supply Rails**
- **5V Input**: USB connector trên ESP32 DevKit
- **3.3V Regulated**: Onboard LDO regulator
- **Ground**: Common ground plane

---

## Assembly Instructions

### **Step 1: Prepare Components**
1. Check all components against the list
2. Verify ESP32 DevKit V1 functionality
3. Test OLED display separately
4. Configure PN532 for SPI mode (check DIP switches)

### **Step 2: Breadboard Layout**
```
Breadboard Layout (Top View):
┌─────────────────────────────────────────────────────┐
│  +   +   +   +   +   +   +   +   +   +   +   +   +  │ ← 3.3V Rail
│  -   -   -   -   -   -   -   -   -   -   -   -   -  │ ← GND Rail
│                                                     │
│  ┌─ ESP32 DevKit V1 ─┐        ┌─ OLED SSD1306 ─┐   │
│  │                   │        │               │   │
│  │ [30 pins layout]  │        │ VCC GND SCL SDA│   │
│  │                   │        └───────────────┘   │
│  └───────────────────┘                            │
│                                                   │
│      ┌─ PN532 Module ─┐    [Mode] [Reset]         │
│      │                │    Button Button          │
│      │ VCC GND SCK... │                           │
│      └────────────────┘                           │
└─────────────────────────────────────────────────────┘
```

### **Step 3: Power Connections**
1. Connect 3.3V rail to all VCC pins
2. Connect GND rail to all ground pins
3. Verify continuity with multimeter

### **Step 4: I2C Connections (OLED)**
1. OLED SCL → ESP32 GPIO 22
2. OLED SDA → ESP32 GPIO 21
3. Double-check I2C address (0x3C)

### **Step 5: SPI Connections (PN532)**
1. PN532 SCK → ESP32 GPIO 18
2. PN532 MISO → ESP32 GPIO 19
3. PN532 MOSI → ESP32 GPIO 23
4. PN532 SS → ESP32 GPIO 5

### **Step 6: Button Connections**
1. Mode button: One pin to GPIO 32, other to GND
2. Reset button: One pin to GPIO 33, other to GND
3. Verify button press registration

---

## 🔍 Testing & Verification

### **Basic Hardware Test**
```cpp
// Test I2C Scanner
#include <Wire.h>
void setup() {
  Wire.begin(21, 22);
  Serial.begin(115200);
  // Scan for I2C devices
  for(byte i = 1; i < 127; i++) {
    Wire.beginTransmission(i);
    if(Wire.endTransmission() == 0) {
      Serial.printf("I2C device at 0x%02X\n", i);
    }
  }
}
```

### **SPI Test**
```cpp
// Test SPI Communication
#include <SPI.h>
void setup() {
  SPI.begin(18, 19, 23, 5); // SCK, MISO, MOSI, SS
  Serial.begin(115200);
  // Test SPI communication
}
```

### **Button Test**
```cpp
// Test Button Response
void setup() {
  pinMode(32, INPUT_PULLUP); // Mode button
  pinMode(33, INPUT_PULLUP); // Reset button
  Serial.begin(115200);
}

void loop() {
  if(digitalRead(32) == LOW) Serial.println("Mode pressed");
  if(digitalRead(33) == LOW) Serial.println("Reset pressed");
  delay(100);
}
```

---

## 📐 PCB Design Considerations

### **Layout Guidelines**
- **Trace Width**: 0.3mm minimum for signals, 0.5mm for power
- **Via Size**: 0.2mm drill, 0.4mm pad
- **Spacing**: 0.15mm minimum between traces
- **Ground Plane**: Solid ground pour on bottom layer

### **Component Placement**
```
PCB Layout (Top View - 60mm x 40mm):
┌─────────────────────────────────────────────┐
│  ┌─OLED─┐                    [RST] [MODE]  │
│  │ ###  │     ┌─ESP32 DevKit V1─┐          │
│  │ ###  │     │                 │          │
│  └──────┘     │                 │          │
│               │                 │          │
│  ┌─PN532─┐    │                 │          │
│  │ ####  │    └─────────────────┘          │
│  │ ####  │                     [USB]       │
│  └───────┘                                 │
└─────────────────────────────────────────────┘
```

### **Signal Integrity**
- **I2C Lines**: Keep traces short, add 4.7kΩ pull-ups if needed
- **SPI Lines**: Minimize trace length, use ground guard traces
- **Power Lines**: Wide traces, decoupling capacitors near ICs
- **Digital Signals**: Minimize crosstalk, use proper routing

---

## Troubleshooting Guide

### **Common Issues & Solutions**

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| OLED not displaying | I2C connection issue | Check wiring, verify address 0x3C |
| NFC not working | SPI misconfiguration | Verify PN532 mode switches, check connections |
| Buttons not responding | Pull-up issue | Ensure INPUT_PULLUP mode, check wiring |
| Device not booting | Power supply issue | Check 5V input, verify 3.3V regulation |
| WiFi not connecting | Antenna issue | Ensure ESP32 antenna is not blocked |
| Intermittent operation | Loose connections | Verify all connections, use flux for soldering |

### **Debug Tools**
- **Multimeter**: Voltage and continuity testing
- **Oscilloscope**: Signal timing analysis
- **Logic Analyzer**: I2C/SPI protocol debugging
- **Serial Monitor**: Real-time debugging output

### **Voltage Check Points**
- **USB Input**: 5.0V ±0.25V
- **3.3V Rail**: 3.3V ±0.1V
- **GPIO High**: 3.3V
- **GPIO Low**: 0V
- **I2C Lines**: 3.3V when idle (with pull-ups)

---

## Performance Specifications

### **Electrical Characteristics**
| Parameter | Min | Typ | Max | Unit |
|-----------|-----|-----|-----|------|
| Supply Voltage | 4.5 | 5.0 | 5.5 | V |
| Current Consumption (Active) | 200 | 250 | 300 | mA |
| Current Consumption (Standby) | 40 | 50 | 60 | mA |
| Operating Temperature | -10 | 25 | 60 | °C |
| I2C Clock Frequency | - | 100 | 400 | kHz |
| SPI Clock Frequency | - | 1 | 8 | MHz |
| NFC Operating Range | 2 | 4 | 6 | cm |

### **Timing Characteristics**
| Function | Typical Time |
|----------|--------------|
| Boot-up | 2-3 seconds |
| QR Code Generation | 200-500ms |
| NFC Tag Write | 500-1000ms |
| Display Update | 50-100ms |
| Button Response | 50ms (debounced) |
| WiFi Connection | 2-5 seconds |

---

## Safety & Compliance

### **Safety Considerations**
- **ESD Protection**: Use proper grounding when handling
- **Overcurrent Protection**: USB port has built-in protection
- **Thermal Management**: Ensure adequate ventilation
- **Mechanical Stress**: Avoid flexing PCB or cables

### **EMC Considerations**
- **2.4GHz WiFi**: FCC Part 15.247 compliance
- **13.56MHz NFC**: ISM band operation
- **Digital Switching**: Minimize EMI with proper PCB design
- **Enclosure**: Recommended for commercial use

**This hardware documentation provides complete information for building, testing, and troubleshooting the Wi-Fi Touch device. Follow all safety guidelines and double-check connections before powering on.**