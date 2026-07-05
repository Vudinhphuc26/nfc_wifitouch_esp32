# Dual Display Setup - Wi-Fi Touch

## Hardware Configuration

### I2C Bus (Shared)
- **SDA Pin**: GPIO 21
- **SCL Pin**: GPIO 22

### Display 1 - QR Code Display (SSD1306)
- **I2C Address**: 0x3C
- **Purpose**: Display WiFi QR Code for scanning
- **Object Name**: `displayQR`

### Display 2 - WiFi Info Display (SSD1306)
- **I2C Address**: 0x3D
- **Purpose**: Display WiFi information (SSID, Password, Security)
- **Object Name**: `displayInfo`

### NFC Module (PN532)
- **Interface**: SPI
- **SS Pin**: GPIO 5

### Buttons
- **Reset Button**: GPIO 33 (INPUT_PULLUP)
- **Mode Button**: REMOVED

## Wiring Diagram

```
ESP32                  Display 1 (QR)        Display 2 (Info)
GPIO 21 (SDA)    -->   SDA (0x3C)      +     SDA (0x3D)
GPIO 22 (SCL)    -->   SCL             +     SCL
3.3V             -->   VCC             +     VCC
GND              -->   GND             +     GND

ESP32                  PN532 NFC
GPIO 5           -->   SS
GPIO 23 (MOSI)   -->   MOSI
GPIO 19 (MISO)   -->   MISO
GPIO 18 (SCK)    -->   SCK

ESP32                  Buttons
GPIO 33          -->   Reset Button --> GND
```

## Key Design Decision

**Single I2C Bus with Two Addresses**: Both displays share the same I2C bus (GPIO 21/22) but use different I2C addresses:
- Display 1 (QR): 0x3C
- Display 2 (Info): 0x3D

This is more stable than using two separate I2C buses and avoids "Bus already started in Slave Mode" errors.

## Display Functions

- `screen_display_qr()` - Display messages on QR screen
- `screen_display_info()` - Display messages on Info screen
- `generateWiFiQRCode()` - Generate and show QR code on Display 1
- `updateWiFiInfoDisplay()` - Update WiFi info on Display 2

## Important Notes

**I2C Address Configuration**: Your second display MUST have address 0x3D. To change it:
1. Look for solder jumpers on the back of the display module
2. Solder/desolder the appropriate jumper to change from 0x3C to 0x3D
3. Common patterns:
   - Some modules: Solder the A0 jumper
   - Others: Desolder the default jumper and solder the alternate

**Power Supply**: Two displays + NFC + ESP32 require adequate power:
- Minimum: 5V 1A
- Recommended: 5V 2A

**I2C Pull-up Resistors**: Most SSD1306 modules have built-in pull-ups. If displays don't work:
- Check connections
- Try adding external 4.7kΩ pull-up resistors on SDA and SCL lines

## Testing

After flashing the code:
1. Serial monitor should show: "Both displays initialized successfully"
2. Display 1 (0x3C) shows QR code
3. Display 2 (0x3D) shows WiFi information
4. Press Reset button to enter configuration mode

## Troubleshooting

**If displays don't initialize:**
```bash
# Use I2C scanner to detect addresses
# Upload this simple sketch to ESP32:
Wire.begin(21, 22);
Wire.beginTransmission(0x3C);
if (Wire.endTransmission() == 0) Serial.println("Found 0x3C");
Wire.beginTransmission(0x3D);
if (Wire.endTransmission() == 0) Serial.println("Found 0x3D");
```

**Common Issues:**
- Both displays at 0x3C → Change one to 0x3D via hardware jumper
- No response → Check wiring and power supply
- Crashes → Ensure adequate power supply (use external power, not just USB)
