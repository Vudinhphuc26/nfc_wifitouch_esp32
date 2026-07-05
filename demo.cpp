#include <Arduino.h>
#include <SPI.h>
#include <PN532_SPI.h>
#include <PN532.h>
#include <NfcAdapter.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <Preferences.h>
#include <vector>
#include <qrcodegen.h>
#include "WiFiPayloadConverter.h"

#define OLED_I2C_ADDRESS 0x3C

// OLED
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// PN532
#define PN532_SS 5 // Chip Select pin for PN532
PN532_SPI pn532spi(SPI, PN532_SS);
NfcAdapter nfc(pn532spi); // Correct initialization

// Mode button
#define MODE_BUTTON_PIN 32
#define RESET_BUTTON_PIN 33 // Define the reset button pin

// WiFi
const char *default_ap_ssid = "Wi-Fi Touch";
const char *default_ap_password = "123456789";
WiFiServer server(80);
Preferences preferences;
String header;
String body;
String ssid;
String password;
bool isAndroidMode = false;
bool resetModeActive = false; // Flag to indicate if reset mode is active
short int mode = 0;

// Function declarations
void screen_display(std::string header, int size_header, std::string line1, std::string line2, std::string line3, int size_line);
void nfc_mode();
void nfc_reset_mode();
void goto_mode();
void startAccessPoint();
void handleClient();
void endResetMode();
void loadPreferences();
void savePreferences();
void generateWiFiQRCode(const char *ssid, const char *password);

void setup()
{
  Serial.begin(115200);
  Wire.begin(21, 22); // Initialize I2C with SDA on GPIO 21 and SCL on GPIO 22

  // Initialize the OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }

  // Initialize buttons
  pinMode(MODE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(RESET_BUTTON_PIN, INPUT_PULLUP);

  // Load preferences
  loadPreferences();

  // Initialize the NFC module
  nfc.begin();

  // Enable the RF field
  nfc.enableRFField();

  nfc_mode();

  // Go to mode
  goto_mode();
}

void loop()
{
  // Check if the mode button is pressed
  if (digitalRead(MODE_BUTTON_PIN) == LOW)
  {
    if (resetModeActive)
    {
      endResetMode();
      resetModeActive = false;
      nfc_mode();
    }
    mode++;
    // Perform action for mode button
    Serial.println("Mode button pressed");

    // Go to mode (android or ios)
    goto_mode();
  }

  // Check if the reset button is pressed
  if (digitalRead(RESET_BUTTON_PIN) == LOW)
  {
    nfc_reset_mode();
    // Perform action for reset button
    Serial.println("Reset button pressed");
    screen_display("Reset mode", 2, "Connect to", std::string("SSID: ") + default_ap_ssid, std::string("Password: ") + default_ap_password, 1);
    startAccessPoint();
    resetModeActive = true; // Set the flag to indicate reset mode is active
  }

  // Handle web server client if reset mode is active
  if (resetModeActive)
  {
    handleClient();
  }

  delay(100);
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

  if (client)
  {
    Serial.println("New Client."); // Print a message out in the serial port
    String currentLine = "";       // Make a String to hold incoming data from the client
    bool isPostRequest = false;
    body = ""; // Clear the body

    while (client.connected())
    {
      if (client.available())
      {
        char c = client.read(); // Read a byte
        Serial.write(c);        // Print it to the serial monitor
        header += c;

        // Check if we are reading the body
        if (header.endsWith("\r\n\r\n") && isPostRequest)
        {
          // Read the body
          while (client.available())
          {
            char b = client.read();
            body += b;
          }
          break;
        }

        // Check if the request is a POST request
        if (header.startsWith("POST /save"))
        {
          isPostRequest = true;
        }

        // If a newline character is detected, clear currentLine
        if (c == '\n' && currentLine.length() == 0)
        {
          // Send the HTTP response
          client.println("HTTP/1.1 200 OK");
          client.println("Content-type:text/html");
          client.println("Connection: close");
          client.println();

          // Display the HTML web page
          client.println("<!DOCTYPE html><html>");
          client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
          client.println("<link rel=\"icon\" href=\"data:,\">");
          client.println("<style>");
          client.println("html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
          client.println("body { margin: 20px; padding: 20px;}");
          client.println(".form-container { max-width: 400px; margin: auto; padding: 20px; border: 1px solid #ddd; border-radius: 10px; box-shadow: 0px 4px 6px rgba(0, 0, 0, 0.1);}");
          client.println(".form-container input[type='text'], .form-container input[type='password'] { width: 100%; padding: 10px; margin: 8px 0; box-sizing: border-box; border: 1px solid #ccc; border-radius: 5px; }");
          client.println(".form-container input[type='submit'] { background-color: #4CAF50; color: white; border: none; padding: 10px 20px; border-radius: 5px; cursor: pointer; font-size: 16px;}");
          client.println(".form-container input[type='submit']:hover { background-color: #45a049; }");
          client.println("</style>");
          client.println("</head>");

          client.println("<body>");
          client.println("<h1>Wi-Fi Touch Reset Mode</h1>");

          // Read and display current saved information
          preferences.begin("wifi", true); // Open in read-only mode
          ssid = preferences.getString("ssid", "Not Set");
          password = preferences.getString("password", "Not Set");
          preferences.end();

          client.println("<div class='form-container'>");
          client.println("<h2>Current Information:</h2>");
          client.println("<p><b>SSID:</b> " + ssid + "</p>");
          client.println("<p><b>Password:</b> " + password + "</p>");
          client.println("</div>");

          // Form to input new SSID and Password
          client.println("<div class='form-container'>");
          client.println("<h2>Update Wi-Fi</h2>");
          client.println("<form action=\"/save_wifi\" method=\"POST\">");
          client.println("SSID: <input type=\"text\" name=\"ssid\" placeholder=\"Enter SSID\"><br>");
          client.println("Password: <input type=\"password\" name=\"password\" placeholder=\"Enter Password\"><br>");
          client.println("<input type=\"submit\" value=\"Save Wi-Fi\">");
          client.println("</form>");
          client.println("</div>");

          client.println("</body></html>");
          client.println();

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
    if (isPostRequest && body.length() > 0)
    {
      if (header.startsWith("POST /save_wifi"))
      {
        // Extract SSID and Password
        int ssidIndex = body.indexOf("ssid=");
        int passwordIndex = body.indexOf("password=");
        if (ssidIndex >= 0)
        {
          ssid = body.substring(ssidIndex + 5, body.indexOf('&', ssidIndex));
          ssid.replace('+', ' '); // Decode URL encoding
          preferences.begin("wifi", false);
          preferences.putString("ssid", ssid);
          preferences.end();
          Serial.println("SSID saved: " + ssid);
        }
        if (passwordIndex >= 0)
        {
          password = body.substring(passwordIndex + 9);
          password.replace('+', ' '); // Decode URL encoding
          preferences.begin("wifi", false);
          preferences.putString("password", password);
          preferences.end();
          Serial.println("Password saved: " + password);
        }
      }
    }

    // Clear the header variable
    header = "";

    // Close the connection
    client.stop();
    Serial.println("Client disconnected.");
    Serial.println("");
  }
}

void endResetMode()
{
  // Stop the Access Point
  WiFi.softAPdisconnect(true);
  Serial.println("Access Point stopped.");

  // Stop the web server
  server.stop();
  Serial.println("Web server stopped.");

  resetModeActive = false; // Reset the flag to indicate reset mode is no longer active
}

void screen_display(std::string header, int size_header, std::string line1, std::string line2, std::string line3, int size_line)
{
  display.clearDisplay();
  display.setTextSize(size_header);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(header.c_str());
  display.setTextSize(size_line);
  display.setCursor(0, 16);
  display.println(line1.c_str());
  display.setCursor(0, 32);
  display.println(line2.c_str());
  display.setCursor(0, 48);
  display.println(line3.c_str());
  display.display();
}

void nfc_mode()
{
  Serial.println("\nNFC Mode");
  screen_display("NFC Mode", 2, "Waiting for", "setup...", "", 2);

  // Enable the RF field
  nfc.enableRFField();

  // Erase previous NFC data
  nfc.erase();
  if (nfc.tagPresent())
  {
    NdefMessage message = NdefMessage();
    std::vector<uint8_t> payload = convertToWfaWscFormat(ssid.c_str(), password.c_str(), 0x0020, 0x0008); // WPA2-Personal, AES

    message.addMimeMediaRecord("application/vnd.wfa.wsc", payload.data(), payload.size());

    bool success = nfc.write(message);
    if (success)
    {
      screen_display("Wi-Fi info", 2, "written to tag", "", "", 2);
      Serial.println("Wi-Fi info written to tag");
    }
    else
    {
      screen_display("Write failed", 2, "Please try", "again", "", 2);
      Serial.println("Write failed. Please try again.");
    }
  }
  else
  {
    Serial.println("No tag detected. Please try again.");
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.println("No Tag Detected");
    display.display(); // Update screen
  }
  nfc.disableRFField();
  delay(500);
}

void nfc_reset_mode()
{
  Serial.println("\nNFC Reset Mode");
  screen_display("Reset Mode", 2, "Waiting for", "setup...", "", 2);

  // Enable the RF field
  nfc.enableRFField();

  // Erase previous NFC data
  nfc.erase();
  if (nfc.tagPresent())
  {
    NdefMessage message = NdefMessage();
    std::vector<uint8_t> payload = convertToWfaWscFormat(default_ap_ssid, default_ap_password, 0x0020, 0x0008); // WPA2-Personal, AES

    message.addMimeMediaRecord("application/vnd.wfa.wsc", payload.data(), payload.size());

    bool success = nfc.write(message);
  }
  nfc.disableRFField();
}

void goto_mode()
{
  switch (mode)
  {
  case 0:
    generateWiFiQRCode(ssid.c_str(), password.c_str());
    break;
  case 1:
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Wi-Fi Info");
    display.setCursor(0, 16);
    display.setTextSize(1);
    display.println("SSID: " + ssid);
    display.println("Password: " + password);
    display.display();
    mode = -1;
    break;
  default:
    break;
  }
}

void loadPreferences()
{
  preferences.begin("wifi", true); // Open in read-only mode
  ssid = preferences.getString("ssid", "Not Set");
  password = preferences.getString("password", "Not Set");
  preferences.end();
}

void savePreferences()
{
  preferences.begin("wifi", false); // Open in read-write mode
  preferences.putString("ssid", ssid);
  preferences.putString("password", password);
  preferences.end();
}

void generateWiFiQRCode(const char *ssid, const char *password)
{
  char qrData[128];
  snprintf(qrData, sizeof(qrData), "WIFI:S:%s;T:WPA;P:%s;;", ssid, password);

  // Print the QR code data to the serial monitor
  // Serial.println("QR Code Data: " + String(qrData));

  uint8_t *qrcode = (uint8_t *)malloc(qrcodegen_BUFFER_LEN_MAX);
  uint8_t *tempBuffer = (uint8_t *)malloc(qrcodegen_BUFFER_LEN_MAX);

  if (qrcode == nullptr || tempBuffer == nullptr)
  {
    Serial.println("Failed to allocate memory for QR code");
    if (qrcode != nullptr)
      free(qrcode);
    if (tempBuffer != nullptr)
      free(tempBuffer);
    return;
  }

  bool ok = qrcodegen_encodeText(qrData, tempBuffer, qrcode, qrcodegen_Ecc_LOW,
                                 qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true);

  if (ok)
  {
    int size = qrcodegen_getSize(qrcode);
    int scale = 2; // Scale factor for the QR code

    // Calculate the top-left corner coordinates to center the QR code
    int xOffset = (128 - size * scale) / 2;
    int yOffset = (64 - size * scale) / 2;

    // // Print the QR code to the serial monitor in block format
    // Serial.println("QR Code:");
    // for (int y = 0; y < size; y++)
    // {
    //   for (int x = 0; x < size; x++)
    //   {
    //     Serial.print(qrcodegen_getModule(qrcode, x, y) ? "\u2588\u2588" : "  ");
    //   }
    //   Serial.println();
    // }

    display.clearDisplay();
    for (int y = 0; y < size; y++)
    {
      for (int x = 0; x < size; x++)
      {
        if (qrcodegen_getModule(qrcode, x, y))
        {
          display.fillRect(x * scale + xOffset, y * scale + yOffset, scale, scale, SSD1306_WHITE);
        }
      }
    }
    display.display();
  }
  else
  {
    Serial.println("Failed to generate QR code");
  }

  free(qrcode);
  free(tempBuffer);
}