# Wi-Fi Touch with Security Options

This updated version of Wi-Fi Touch supports various Wi-Fi network security types.

## New Features

### 1. Web interface with security selection
- **Open (No password)**: Open network, no password required
- **WEP**: WEP security (not recommended)
- **WPA/WPA2-Personal**: WPA or WPA2 security with pre-shared key
- **WPA2-Personal**: WPA2 security with pre-shared key (recommended)
- **WPA3-Personal**: WPA3 security with pre-shared key (best)

### 2. Automatic QR Code and NFC Generation
When saving Wi-Fi information, the system will automatically:
- Generate a QR Code matching the selected security type
- Write information to the NFC tag using the standard WFA WSC format

### 3. Smart Interface
- Automatically hide password field when selecting "Open"
- Display current security settings
- Appropriate validation for each security type

## How to Use

### Reset Mode (Configuration)
1. Press the Reset button on the device
2. Connect to the "Wi-Fi Touch" Wi-Fi network (password: 123456789)
3. Open a web browser and navigate to the displayed IP address
4. Fill in the information:
   - **SSID**: Wi-Fi network name
   - **Password**: Password (automatically hidden if Open is selected)
   - **Security Type**: Select the appropriate security type
5. Click "Save & Generate"

### Normal Operation Mode
- **Mode 0**: Display QR Code with Wi-Fi information
- **Mode 1**: Display detailed information (SSID, Password, Security)

### NFC Mode
- Place the NFC tag near the device to write Wi-Fi information
- Information is written using the WFA WSC standard, compatible with most Android and iOS devices

## NFC Security Codes

Security codes used in NFC:
- **Open**: 0x0001 (Auth), 0x0001 (Encrypt)
- **WEP**: 0x0002 (Auth), 0x0002 (Encrypt)
- **WPA**: 0x0020 (Auth), 0x0004 (TKIP)
- **WPA2**: 0x0020 (Auth), 0x0008 (AES)
- **WPA3**: 0x0020 (Auth), 0x0008 (AES)

## QR Code Format

The QR Code is generated according to the standard:
- Open: `WIFI:S:SSID;T:nopass;;`
- With password: `WIFI:S:SSID;T:WPA;P:PASSWORD;;`

## Notes
- Wi-Fi credentials are saved to the ESP32 flash memory
- Each time settings change, the QR Code and NFC are automatically updated
- WPA2 or WPA3 is recommended for best security