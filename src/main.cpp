#include <Arduino.h>
#include <SPI.h>
#include <PN532_SPI.h>
#include <PN532.h>
#include <NfcAdapter.h>
#include "NdefMessage.h"
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <Preferences.h>
#include <vector>
#include <qrcodegen.h>
#include "WiFiPayloadConverter.h"

// Hardware Configuration
// Two separate I2C buses for displays (both at 0x3C)
#define OLED_ADDRESS 0x3C // Both displays use same address

// Display 1 - QR Code (I2C Bus 0)
#define I2C1_SDA_PIN 21
#define I2C1_SCL_PIN 22

// Display 2 - WiFi Info (I2C Bus 1)
#define I2C2_SDA_PIN 25
#define I2C2_SCL_PIN 26

#define PN532_SS 5

// Timing Constants
#define LOOP_DELAY 100
#define NFC_TIMEOUT 500

// WiFi Constants
#define MAX_SSID_LENGTH 32
#define MAX_PASSWORD_LENGTH 64
#define QR_DATA_BUFFER_SIZE 128

// Security Type Codes (using constexpr for type safety)
constexpr uint16_t SECURITY_OPEN = 0x0001;
constexpr uint16_t SECURITY_WEP = 0x0002;
constexpr uint16_t SECURITY_WPA = 0x0020;
constexpr uint16_t ENCRYPTION_NONE = 0x0001;
constexpr uint16_t ENCRYPTION_WEP = 0x0002;
constexpr uint16_t ENCRYPTION_TKIP = 0x0004;
constexpr uint16_t ENCRYPTION_AES = 0x0008;

// WiFi Settings Structure
struct WiFiSettings
{
  String ssid = "Not Set";
  String password = "Not Set";
  String securityType = "WPA2";
};

// Hardware Objects
TwoWire I2C_Bus1 = TwoWire(0);                        // I2C Bus 0 for Display 1
TwoWire I2C_Bus2 = TwoWire(1);                        // I2C Bus 1 for Display 2
Adafruit_SSD1306 displayQR(128, 64, &I2C_Bus1, -1);   // Display for QR Code
Adafruit_SSD1306 displayInfo(128, 64, &I2C_Bus2, -1); // Display for WiFi Info
PN532_SPI pn532spi(SPI, PN532_SS);
NfcAdapter nfc(pn532spi); // NFC Adapter for writing tags
WiFiServer server(80);
Preferences preferences;

// Application State
WiFiSettings wifiSettings;
constexpr const char *default_ap_ssid = "Wi-Fi Touch Config";
constexpr const char *default_ap_password = "123456789";
String httpHeader;
String httpBody;

// Function declarations
void screen_display_qr(const char *header, int size_header, const char *line1, const char *line2, const char *line3, int size_line);
void screen_display_info(const char *header, int size_header, const char *line1, const char *line2, const char *line3, int size_line);
void writeWiFiToNFC();
void startAccessPoint();
void handleClient();
void loadPreferences();
void savePreferences();
void generateWiFiQRCode(const char *ssid, const char *password, const char *security);
void updateWiFiInfoDisplay();
int getSecurityTypeCode(const String &securityType);
int getEncryptionTypeCode(const String &securityType);
void parseWiFiSettings(const String &body);
void displayWiFiInfo();
void sendHTMLPage(WiFiClient &client);
String urlDecode(const String &str);

void setup()
{
  Serial.begin(115200);

  // Initialize I2C Bus 0 for Display 1 (QR)
  I2C_Bus1.begin(I2C1_SDA_PIN, I2C1_SCL_PIN);

  // Initialize I2C Bus 1 for Display 2 (Info)
  I2C_Bus2.begin(I2C2_SDA_PIN, I2C2_SCL_PIN);

  // Initialize Display 1 (QR Code) at 0x3C on Bus 0
  if (!displayQR.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS))
  {
    Serial.println(F("SSD1306 Display 1 (QR) at 0x3C failed"));
    for (;;)
      ;
  }

  // Initialize Display 2 (WiFi Info) at 0x3C on Bus 1
  if (!displayInfo.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS))
  {
    Serial.println(F("SSD1306 Display 2 (Info) at 0x3C failed"));
    for (;;)
      ;
  }

  Serial.println("Both displays initialized successfully");

  // Load preferences
  loadPreferences();

  // Initialize PN532 NFC Adapter
  Serial.println("Initializing PN532 NFC Adapter...");
  nfc.begin();
  Serial.println("PN532 NFC initialized - Ready to write tags");

  // Start Access Point immediately
  startAccessPoint();
  Serial.println("Device started in Config Mode");

  // Generate and display QR code
  generateWiFiQRCode(wifiSettings.ssid.c_str(), wifiSettings.password.c_str(), wifiSettings.securityType.c_str());

  // Display WiFi info on second screen
  updateWiFiInfoDisplay();

  Serial.println("Setup complete - Device in Config Mode, displays showing WiFi info");
}
void loop()
{
  // Always handle web server clients (always in Config mode)
  handleClient();

  // Display shows QR code and WiFi info continuously
  // User manually places NFC tag when needed to write credentials

  delay(LOOP_DELAY);
}

void startAccessPoint()
{
  // Start Access Point mode
  Serial.println("Starting Access Point...");
  WiFi.softAP(default_ap_ssid, default_ap_password);

  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  // Start the web server
  server.begin();
}

void handleClient()
{
  WiFiClient client = server.available(); // Listen for incoming clients

  if (!client)
  {
    return;
  }

  Serial.println("New Client."); // Print a message out in the serial port
  String currentLine = "";
  bool isPostRequest = false;
  httpBody = "";
  httpHeader = ""; // Clear header at start

  while (client.connected())
  {
    if (client.available())
    {
      char c = client.read();
      Serial.write(c);
      httpHeader += c;

      // Check if we are reading the body
      if (httpHeader.endsWith("\r\n\r\n") && isPostRequest)
      {
        // Read the body
        while (client.available())
        {
          httpBody += (char)client.read();
        }
        break;
      }

      // Check if the request is a POST request
      if (httpHeader.startsWith("POST /save"))
      {
        isPostRequest = true;
      }

      // If a newline character is detected, clear currentLine
      if (c == '\n' && currentLine.length() == 0)
      {
        sendHTMLPage(client);
        break;
      }

      if (c == '\n')
      {
        currentLine = "";
      }
      else if (c != '\r')
      {
        currentLine += c;
      }
    }
  }

  // Check if it's a POST request with a body
  if (isPostRequest && httpBody.length() > 0)
  {
    if (httpHeader.startsWith("POST /save_wifi"))
    {
      parseWiFiSettings(httpBody);
      savePreferences();

      Serial.println("Wi-Fi settings saved:");
      Serial.println("SSID: " + wifiSettings.ssid);
      Serial.println("Password: " + wifiSettings.password);
      Serial.println("Security: " + wifiSettings.securityType);

      // Generate QR Code on display 1
      Serial.println("Generating QR Code...");
      generateWiFiQRCode(wifiSettings.ssid.c_str(), wifiSettings.password.c_str(), wifiSettings.securityType.c_str());

      // Update WiFi info on display 2
      updateWiFiInfoDisplay();

      // Write new WiFi credentials to NFC tag
      writeWiFiToNFC();

      // Send success page
      client.println(F("HTTP/1.1 200 OK"));
      client.println(F("Content-type:text/html"));
      client.println(F("Connection: close"));
      client.println();

      // HTML Success Page
      client.println(F("<!DOCTYPE html><html lang='en'><head>"));
      client.println(F("<meta charset='UTF-8'>"));
      client.println(F("<meta name='viewport' content='width=device-width, initial-scale=1.0'>"));
      client.println(F("<title>Wi-Fi Saved Successfully</title>"));
      client.println(F("<style>"));
      client.println(F("body{font-family:Arial,sans-serif;background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);color:#fff;display:flex;justify-content:center;align-items:center;height:100vh;margin:0}"));
      client.println(F(".container{background:#fff;color:#333;padding:40px;border-radius:15px;box-shadow:0 10px 30px rgba(0,0,0,0.3);text-align:center;max-width:500px;animation:fadeIn 0.5s ease-in}"));
      client.println(F("@keyframes fadeIn{from{opacity:0;transform:translateY(-20px)}to{opacity:1;transform:translateY(0)}}"));
      client.println(F(".success-icon{width:80px;height:80px;margin:0 auto 20px;border-radius:50%;background:#4CAF50;display:flex;align-items:center;justify-content:center;animation:scaleIn 0.5s ease-in}"));
      client.println(F("@keyframes scaleIn{from{transform:scale(0)}to{transform:scale(1)}}"));
      client.println(F("h1{color:#4CAF50;margin:10px 0}"));
      client.println(F(".info-box{background:#f5f5f5;padding:20px;border-radius:10px;margin:20px 0;text-align:left}"));
      client.println(F(".info-box p{margin:10px 0;font-size:14px}"));
      client.println(F(".info-box b{color:#667eea}"));
      client.println(F(".btn{display:inline-block;margin-top:20px;padding:12px 30px;background:#667eea;color:#fff;text-decoration:none;border-radius:25px;transition:0.3s;border:none;cursor:pointer;font-size:16px}"));
      client.println(F(".btn:hover{background:#764ba2;transform:translateY(-2px);box-shadow:0 5px 15px rgba(0,0,0,0.2)}"));
      client.println(F(".instructions{margin-top:20px}"));
      client.println(F(".status-item{display:flex;align-items:center;padding:8px 0;font-size:14px;color:#666}"));
      client.println(F(".status-dot{width:8px;height:8px;background:#4CAF50;border-radius:50%;margin-right:10px}"));
      client.println(F("</style></head><body>"));
      client.println(F("<div class='container'>"));
      client.println(F("<div class='success-icon'>"));
      client.println(F("<svg width='50' height='50' viewBox='0 0 24 24' fill='none' stroke='white' stroke-width='3'>"));
      client.println(F("<polyline points='20 6 9 17 4 12'></polyline>"));
      client.println(F("</svg>"));
      client.println(F("</div>"));
      client.println(F("<h1>Success!</h1>"));
      client.println(F("<p style='font-size:18px;color:#666'>Wi-Fi settings saved successfully</p>"));

      client.println(F("<div class='info-box'>"));
      client.println(F("<p><b>SSID:</b> "));
      client.print(wifiSettings.ssid);
      client.println(F("</p>"));
      client.println(F("<p><b>Password:</b> "));
      if (wifiSettings.securityType == "Open")
      {
        client.print(F("(No Password)"));
      }
      else
      {
        client.print(F("●●●●●●●●"));
      }
      client.println(F("</p>"));
      client.println(F("<p><b>Security:</b> "));
      client.print(wifiSettings.securityType);
      client.println(F("</p>"));
      client.println(F("</div>"));

      client.println(F("<div class='instructions'>"));
      client.println(F("<div class='status-item'><span class='status-dot'></span>QR Code generated on OLED display</div>"));
      client.println(F("<div class='status-item'><span class='status-dot'></span>Wi-Fi info updated on info display</div>"));
      client.println(F("<div class='status-item'><span class='status-dot'></span>Ready to write to NFC tag</div>"));
      client.println(F("</div>"));

      client.println(F("<a href='/' class='btn'>← Back to Settings</a>"));
      client.println(F("</div></body></html>"));
    }
  }

  // Close the connection
  client.stop();
  Serial.println("Client disconnected.");
  Serial.println("");
}

// Display on QR screen
void screen_display_qr(const char *header, int size_header, const char *line1, const char *line2, const char *line3, int size_line)
{
  displayQR.clearDisplay();
  displayQR.setTextSize(size_header);
  displayQR.setTextColor(SSD1306_WHITE);
  displayQR.setCursor(0, 0);
  displayQR.println(header);
  displayQR.setTextSize(size_line);
  displayQR.setCursor(0, 16);
  displayQR.println(line1);
  displayQR.setCursor(0, 32);
  displayQR.println(line2);
  displayQR.setCursor(0, 48);
  displayQR.println(line3);
  displayQR.display();
}

// Display on Info screen
void screen_display_info(const char *header, int size_header, const char *line1, const char *line2, const char *line3, int size_line)
{
  displayInfo.clearDisplay();
  displayInfo.setTextSize(size_header);
  displayInfo.setTextColor(SSD1306_WHITE);
  displayInfo.setCursor(0, 0);
  displayInfo.println(header);
  displayInfo.setTextSize(size_line);
  displayInfo.setCursor(0, 16);
  displayInfo.println(line1);
  displayInfo.setCursor(0, 32);
  displayInfo.println(line2);
  displayInfo.setCursor(0, 48);
  displayInfo.println(line3);
  displayInfo.display();
}

// Write WiFi credentials to NFC tag (based on demo.cpp)
void writeWiFiToNFC()
{
  Serial.println("\nWriting WiFi to NFC Tag...");

  // Enable the RF field
  nfc.enableRFField();

  // Check if tag is present
  if (nfc.tagPresent())
  {
    Serial.println("Tag detected!");

    // If SSID is not set, skip writing
    if (wifiSettings.ssid.length() == 0 || wifiSettings.ssid == "Not Set")
    {
      Serial.println("SSID not set - cannot write to tag");
      nfc.disableRFField();
      return;
    }

    // Erase previous NFC data
    nfc.erase();
    delay(100);

    // Create NDEF message with WiFi credentials
    NdefMessage message = NdefMessage();
    int securityCode = getSecurityTypeCode(wifiSettings.securityType);
    int encryptionCode = getEncryptionTypeCode(wifiSettings.securityType);
    std::vector<uint8_t> payload = convertToWfaWscFormat(
        wifiSettings.ssid.c_str(),
        wifiSettings.password.c_str(),
        securityCode,
        encryptionCode);

    message.addMimeMediaRecord("application/vnd.wfa.wsc", payload.data(), payload.size());

    // Write to tag
    bool success = nfc.write(message);
    if (success)
    {
      Serial.println("✓ WiFi info written to tag successfully");

      // Restore QR code and WiFi info displays
      generateWiFiQRCode(wifiSettings.ssid.c_str(), wifiSettings.password.c_str(), wifiSettings.securityType.c_str());
      updateWiFiInfoDisplay();
    }
    else
    {
      Serial.println("✗ Write failed");

      // Restore displays
      generateWiFiQRCode(wifiSettings.ssid.c_str(), wifiSettings.password.c_str(), wifiSettings.securityType.c_str());
      updateWiFiInfoDisplay();
    }
  }
  else
  {
    Serial.println("No tag detected");
  }

  nfc.disableRFField();
}

void loadPreferences()
{
  preferences.begin("wifi", true);
  wifiSettings.ssid = preferences.getString("ssid", "Not Set");
  wifiSettings.password = preferences.getString("password", "Not Set");
  wifiSettings.securityType = preferences.getString("security", "WPA2");
  preferences.end();
}

void savePreferences()
{
  preferences.begin("wifi", false);
  preferences.putString("ssid", wifiSettings.ssid);
  preferences.putString("password", wifiSettings.password);
  preferences.putString("security", wifiSettings.securityType);
  preferences.end();
}

void generateWiFiQRCode(const char *ssid, const char *password, const char *security)
{
  if (!ssid || strlen(ssid) == 0)
  {
    Serial.println("Error: SSID is empty");
    return;
  }

  char qrData[QR_DATA_BUFFER_SIZE];
  String secType = String(security);

  // Map security types to QR code format
  const char *qrSecurity = "WPA"; // Default
  if (secType == "Open" || secType == "OPEN")
  {
    qrSecurity = "nopass";
  }
  else if (secType == "WEP")
  {
    qrSecurity = "WEP";
  }

  // Create QR data string
  int result;
  if (strcmp(qrSecurity, "nopass") == 0)
  {
    result = snprintf(qrData, sizeof(qrData), "WIFI:S:%s;T:%s;;", ssid, qrSecurity);
  }
  else
  {
    result = snprintf(qrData, sizeof(qrData), "WIFI:S:%s;T:%s;P:%s;;", ssid, qrSecurity, password);
  }

  if (result >= QR_DATA_BUFFER_SIZE)
  {
    Serial.println("Error: QR data too long");
    return;
  }

  uint8_t *qrcode = (uint8_t *)malloc(qrcodegen_BUFFER_LEN_MAX);
  uint8_t *tempBuffer = (uint8_t *)malloc(qrcodegen_BUFFER_LEN_MAX);

  if (!qrcode || !tempBuffer)
  {
    Serial.println("Failed to allocate memory for QR code");
    free(qrcode);
    free(tempBuffer);
    return;
  }

  bool ok = qrcodegen_encodeText(qrData, tempBuffer, qrcode, qrcodegen_Ecc_LOW,
                                 qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true);

  if (ok)
  {
    int size = qrcodegen_getSize(qrcode);
    constexpr int scale = 2; // Scale factor for the QR code

    // Calculate the top-left corner coordinates to center the QR code
    int xOffset = (128 - size * scale) / 2;
    int yOffset = (64 - size * scale) / 2;

    displayQR.clearDisplay();

    // Draw QR code
    for (int y = 0; y < size; y++)
    {
      for (int x = 0; x < size; x++)
      {
        if (qrcodegen_getModule(qrcode, x, y))
        {
          displayQR.fillRect(x * scale + xOffset, y * scale + yOffset, scale, scale, SSD1306_WHITE);
        }
      }
    }

    displayQR.display();
  }
  else
  {
    Serial.println("Failed to generate QR code");
  }

  free(qrcode);
  free(tempBuffer);
}

int getSecurityTypeCode(const String &securityType)
{
  if (securityType == "Open")
    return SECURITY_OPEN;
  else if (securityType == "WEP")
    return SECURITY_WEP;
  else if (securityType == "WPA" || securityType == "WPA2" || securityType == "WPA3")
    return SECURITY_WPA;
  return SECURITY_WPA; // Default to WPA2
}

int getEncryptionTypeCode(const String &securityType)
{
  if (securityType == "Open")
    return ENCRYPTION_NONE;
  else if (securityType == "WEP")
    return ENCRYPTION_WEP;
  else if (securityType == "WPA")
    return ENCRYPTION_TKIP;
  else if (securityType == "WPA2" || securityType == "WPA3")
    return ENCRYPTION_AES;
  return ENCRYPTION_AES; // Default to AES
}

// Parse WiFi settings from HTTP POST body
void parseWiFiSettings(const String &body)
{
  // Extract SSID
  int ssidIndex = body.indexOf("ssid=");
  if (ssidIndex >= 0)
  {
    int endIndex = body.indexOf('&', ssidIndex);
    if (endIndex == -1)
      endIndex = body.length();
    wifiSettings.ssid = urlDecode(body.substring(ssidIndex + 5, endIndex));
  }

  // Extract Password
  int passwordIndex = body.indexOf("password=");
  if (passwordIndex >= 0)
  {
    int endIndex = body.indexOf('&', passwordIndex);
    if (endIndex == -1)
      endIndex = body.length();
    wifiSettings.password = urlDecode(body.substring(passwordIndex + 9, endIndex));
  }

  // Extract Security Type
  int securityIndex = body.indexOf("security=");
  if (securityIndex >= 0)
  {
    int endIndex = body.indexOf('&', securityIndex);
    if (endIndex == -1)
      endIndex = body.length();
    wifiSettings.securityType = urlDecode(body.substring(securityIndex + 9, endIndex));
  }
}

// Print security option for dropdown (inline helper)
inline void printSecurityOption(WiFiClient &client, const String &value, const String &text, const String &selected)
{
  client.print(F("<option value=\""));
  client.print(value);
  client.print(F("\""));
  if (selected == value)
    client.print(F(" selected"));
  client.print(F(">"));
  client.print(text);
  client.println(F("</option>"));
}

// Display WiFi info on Info OLED with improved layout
void displayWiFiInfo()
{
  displayInfo.clearDisplay();
  displayInfo.setTextSize(1);
  displayInfo.setTextColor(SSD1306_WHITE);

  // Draw border
  displayInfo.drawRect(0, 0, 128, 64, SSD1306_WHITE);

  const int margin_x = 4;

  // Header
  displayInfo.setCursor(margin_x, 4);
  displayInfo.println(F("Wi-Fi Information"));

  // Double line separator
  displayInfo.drawLine(1, 15, 127, 15, SSD1306_WHITE);
  displayInfo.drawLine(1, 16, 127, 16, SSD1306_WHITE);

  // SSID
  displayInfo.setCursor(margin_x, 22);
  displayInfo.print(F("SSID: "));
  String ssid = wifiSettings.ssid;
  if (ssid.length() > 15)
    ssid = ssid.substring(0, 12) + "...";
  displayInfo.println(ssid);

  // Password
  displayInfo.setCursor(margin_x, 34);
  displayInfo.print(F("Pass: "));
  String pass = wifiSettings.password;
  if (pass.length() > 15)
    pass = pass.substring(0, 12) + "...";
  displayInfo.println(pass);

  // Security type
  displayInfo.setCursor(margin_x, 46);
  displayInfo.print(F("Sec: "));
  displayInfo.println(wifiSettings.securityType);

  displayInfo.display();
}

// Update WiFi info display (wrapper function)
void updateWiFiInfoDisplay()
{
  displayWiFiInfo();
}

// URL decode function
String urlDecode(const String &str)
{
  String decoded = str;
  decoded.replace("+", " ");
  decoded.replace("%20", " ");
  decoded.replace("%21", "!");
  decoded.replace("%22", "\"");
  decoded.replace("%23", "#");
  decoded.replace("%24", "$");
  decoded.replace("%25", "%");
  decoded.replace("%26", "&");
  decoded.replace("%27", "'");
  decoded.replace("%28", "(");
  decoded.replace("%29", ")");
  decoded.replace("%2A", "*");
  decoded.replace("%2B", "+");
  decoded.replace("%2C", ",");
  decoded.replace("%2D", "-");
  decoded.replace("%2E", ".");
  decoded.replace("%2F", "/");
  return decoded;
}

// Send complete HTML page to client
void sendHTMLPage(WiFiClient &client)
{
  loadPreferences();

  // Send HTTP headers
  client.println(F("HTTP/1.1 200 OK"));
  client.println(F("Content-type:text/html"));
  client.println(F("Connection: close"));
  client.println();

  // Send HTML page
  client.println(F("<!DOCTYPE html><html>"));
  client.println(F("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"));
  client.println(F("<link rel=\"icon\" href=\"data:,\">"));

  // CSS Styles
  client.println(F("<style>"));
  client.println(F("*{margin:0;padding:0;box-sizing:border-box}"));
  client.println(F("body{font-family:'Segoe UI',Tahoma,Geneva,Verdana,sans-serif;background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);min-height:100vh;padding:20px}"));
  client.println(F("h1{color:#fff;text-align:center;margin:20px 0;font-size:32px;text-shadow:2px 2px 4px rgba(0,0,0,0.2)}"));
  client.println(F(".form-container{max-width:450px;margin:20px auto;padding:30px;background:#fff;border-radius:15px;box-shadow:0 10px 30px rgba(0,0,0,0.3);transition:transform 0.3s}"));
  client.println(F(".form-container:hover{transform:translateY(-5px)}"));
  client.println(F(".form-container h2{color:#667eea;margin-bottom:20px;font-size:24px;border-bottom:3px solid #667eea;padding-bottom:10px}"));
  client.println(F(".info-display{background:linear-gradient(135deg,#f5f7fa 0%,#c3cfe2 100%);padding:15px;border-radius:10px;margin:15px 0}"));
  client.println(F(".info-display p{margin:8px 0;color:#333;font-size:15px}"));
  client.println(F(".info-display b{color:#667eea}"));
  client.println(F("label{display:block;margin-top:15px;color:#555;font-weight:600;font-size:14px}"));
  client.println(F("input[type='text'],input[type='password'],select{width:100%;padding:12px;margin:8px 0;border:2px solid #e0e0e0;border-radius:8px;font-size:15px;transition:border 0.3s}"));
  client.println(F("input[type='text']:focus,input[type='password']:focus,select:focus{outline:none;border-color:#667eea}"));
  client.println(F("input[type='submit']{width:100%;background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);color:#fff;border:none;padding:14px;border-radius:8px;cursor:pointer;font-size:16px;font-weight:600;margin-top:20px;transition:0.3s}"));
  client.println(F("input[type='submit']:hover{transform:translateY(-2px);box-shadow:0 5px 15px rgba(102,126,234,0.4)}"));
  client.println(F(".hidden{display:none}"));
  client.println(F("</style>"));

  // JavaScript
  client.println(F("<script>"));
  client.println(F("function togglePassword(){"));
  client.println(F("var security=document.getElementsByName('security')[0].value;"));
  client.println(F("var passwordField=document.getElementById('passwordField');"));
  client.println(F("if(security==='Open'){"));
  client.println(F("passwordField.classList.add('hidden');"));
  client.println(F("document.getElementsByName('password')[0].required=false;"));
  client.println(F("}else{"));
  client.println(F("passwordField.classList.remove('hidden');"));
  client.println(F("document.getElementsByName('password')[0].required=true;"));
  client.println(F("}}"));
  client.println(F("</script>"));
  client.println(F("</head>"));

  // Body
  client.println(F("<body>"));
  client.println(F("<h1>Wi-Fi Touch Setup</h1>"));

  // Current Information
  client.println(F("<div class='form-container'>"));
  client.println(F("<h2>Current Settings</h2>"));
  client.println(F("<div class='info-display'>"));
  client.print(F("<p><b>SSID:</b> "));
  client.print(wifiSettings.ssid);
  client.println(F("</p>"));

  String passwordDisplay = (wifiSettings.password == "Not Set") ? "Not Set" : "********";
  client.print(F("<p><b>Password:</b> "));
  client.print(passwordDisplay);
  client.println(F("</p>"));

  client.print(F("<p><b>Security:</b> "));
  client.print(wifiSettings.securityType);
  client.println(F("</p>"));
  client.println(F("</div>"));
  client.println(F("</div>"));

  // Update Form
  client.println(F("<div class='form-container'>"));
  client.println(F("<h2>Update Wi-Fi Settings</h2>"));
  client.println(F("<form action='/save_wifi' method='POST'>"));
  client.println(F("<label>SSID</label>"));
  client.println(F("<input type='text' name='ssid' placeholder='Enter Wi-Fi Network Name' required>"));
  client.println(F("<div id='passwordField'>"));
  client.println(F("<label>Password</label>"));
  client.println(F("<input type='password' name='password' placeholder='Enter Wi-Fi Password' required>"));
  client.println(F("</div>"));
  client.println(F("<label>Security Type</label>"));
  client.println(F("<select name='security' onchange='togglePassword()'>"));

  printSecurityOption(client, "Open", "Open (No Password)", wifiSettings.securityType);
  printSecurityOption(client, "WEP", "WEP", wifiSettings.securityType);
  printSecurityOption(client, "WPA", "WPA/WPA2-Personal", wifiSettings.securityType);
  printSecurityOption(client, "WPA2", "WPA2-Personal", wifiSettings.securityType);
  printSecurityOption(client, "WPA3", "WPA3-Personal", wifiSettings.securityType);

  client.println(F("</select>"));
  client.println(F("<input type='submit' value='Save & Generate QR Code'>"));
  client.println(F("</form>"));
  client.println(F("</div>"));

  client.println(F("<script>window.onload=function(){togglePassword()}</script>"));
  client.println(F("</body></html>"));
}