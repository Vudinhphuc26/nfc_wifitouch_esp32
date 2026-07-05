# Web Interface Testing Instructions for Wi-Fi Touch

## Hardware Preparation (If available)

### Connect ESP32:
1. Connect ESP32 to computer via USB cable
2. Check available USB port:
   ```bash
   ls /dev/cu.* 
   ```
3. Update `upload_port` in `platformio.ini` with the correct port

### Upload code:
```bash
export PATH="$PATH:/Users/phucvu/Library/Python/3.9/bin"
cd "/Users/phucvu/Documents/Introduction to Electrical and Electronic Engineering/nfc_wifitouch_esp32"
pio run --target upload
```

## Web Interface Testing (With hardware)

### Step 1: Activate Reset Mode
1. Press and hold the **Reset** button (GPIO 33) on ESP32
2. The OLED screen will display "Reset mode" 
3. ESP32 will create an Access Point with:
   - **SSID:** "Wi-Fi Touch"
   - **Password:** "123456789"

### Step 2: Connect to Access Point
1. On your phone/computer, open Wi-Fi settings
2. Search for and connect to the "Wi-Fi Touch" network
3. Enter password: "123456789"
4. Wait for successful connection

### Step 3: Access the Web Interface
1. Open a web browser
2. Navigate to: `http://192.168.4.1` (default IP of ESP32 AP)
3. You will see a web page with:
   - **Current Information:** Displays active SSID, Password, and Security
   - **Update Wi-Fi:** Form to update with new information

### Step 4: Test Features
1. **Test Security dropdown:**
   - Select "Open" -> Password field will hide automatically
   - Select "WPA2" -> Password field will show again and required=true

2. **Test form submission:**
   - Enter SSID: "TestNetwork"
   - Enter Password: "testpass123" (unless Open is selected)
   - Select Security Type: "WPA2"
   - Click "Save & Generate"

3. **Check results:**
   - ESP32 will automatically generate a QR Code
   - Call nfc_mode() to write to NFC
   - Screen will update with the new information

## Web Interface Testing (Without hardware)

### Create mock server to test HTML/CSS/JavaScript:

```bash
# Create test HTML file
cat > test_wifi_interface.html << 'EOF'
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}
        body { margin: 20px; padding: 20px;}
        .form-container { max-width: 400px; margin: auto; padding: 20px; border: 1px solid #ddd; border-radius: 10px; box-shadow: 0px 4px 6px rgba(0, 0, 0, 0.1);}
        .form-container input[type='text'], .form-container input[type='password'] { width: 100%; padding: 10px; margin: 8px 0; box-sizing: border-box; border: 1px solid #ccc; border-radius: 5px; }
        .form-container input[type='submit'] { background-color: #4CAF50; color: white; border: none; padding: 10px 20px; border-radius: 5px; cursor: pointer; font-size: 16px;}
        .form-container input[type='submit']:hover { background-color: #45a049; }
        .hidden { display: none; }
    </style>
    <script>
        function togglePassword() {
            var security = document.getElementsByName('security')[0].value;
            var passwordField = document.getElementById('passwordField');
            if (security === 'Open') {
                passwordField.classList.add('hidden');
                document.getElementsByName('password')[0].required = false;
            } else {
                passwordField.classList.remove('hidden');
                document.getElementsByName('password')[0].required = true;
            }
        }
    </script>
</head>
<body>
    <h1>Wi-Fi Touch Reset Mode</h1>
    
    <div class='form-container'>
        <h2>Current Information:</h2>
        <p><b>SSID:</b> TestNetwork</p>
        <p><b>Password:</b> ********</p>
        <p><b>Security:</b> WPA2</p>
    </div>
    
    <div class='form-container'>
        <h2>Update Wi-Fi</h2>
        <form action="/save_wifi" method="POST">
            SSID: <input type="text" name="ssid" placeholder="Enter SSID" required><br>
            <div id="passwordField">Password: <input type="password" name="password" placeholder="Enter Password" required><br></div>
            Security Type: <select name="security" onchange="togglePassword()" style="width: 100%; padding: 10px; margin: 8px 0; box-sizing: border-box; border: 1px solid #ccc; border-radius: 5px;">
                <option value="Open">Open (No Password)</option>
                <option value="WEP">WEP</option>
                <option value="WPA">WPA/WPA2-Personal</option>
                <option value="WPA2" selected>WPA2-Personal</option>
                <option value="WPA3">WPA3-Personal</option>
            </select><br>
            <input type="submit" value="Save & Generate" style="background-color: #2196F3;">
        </form>
    </div>
    
    <script>window.onload = function() { togglePassword(); }</script>
</body>
</html>
EOF

# Open file in browser
open test_wifi_interface.html
```

### Test JavaScript features:
1. **Test dropdown interaction:**
   - Select "Open" -> Password field will hide
   - Select any other option -> Password field will show again

2. **Test form validation:**
   - Try submitting without entering SSID -> Will show required error
   - Select "Open" and submit -> Password is not required
   - Select "WPA2" and submit without password -> Will show required error

3. **Test responsive design:**
   - Resize the browser window
   - Test on mobile simulator

## Check Serial Monitor Output

```bash
# Monitor serial output from ESP32
export PATH="$PATH:/Users/phucvu/Library/Python/3.9/bin"
cd "/Users/phucvu/Documents/Introduction to Electrical and Electronic Engineering/nfc_wifitouch_esp32"
pio device monitor
```

### Expected Output:
```
Starting Access Point...
AP IP address: 192.168.4.1
New Client.
POST /save_wifi HTTP/1.1
Wi-Fi settings saved:
SSID: TestNetwork
Password: testpass123
Security: WPA2
Generating QR Code and writing NFC...
```

## Edge Cases Testing

1. **SSID with spaces:**
   - Enter: "My Network Name"
   - Verify URL encoding works correctly

2. **Complex Password:**
   - Enter: "P@ssw0rd!123"
   - Verify special characters are handled correctly

3. **Security type Open:**
   - Select "Open"
   - Verify QR code format: `WIFI:S:SSID;T:nopass;;`

4. **Other security types:**
   - WPA2: `WIFI:S:SSID;T:WPA;P:PASSWORD;;`
   - WEP: `WIFI:S:SSID;T:WEP;P:PASSWORD;;`

## Expected Results

### After successful form submission:
1. ESP32 saves information to Preferences
2. Automatically generates QR Code with appropriate format
3. Calls nfc_mode() to write information to NFC tag
4. OLED screen displays QR Code or success message
5. Can press Mode button to view detailed info

### Expected Serial Log:
```
Wi-Fi settings saved:
SSID: [SSID_entered]
Password: [Password_entered] 
Security: [Security_selected]
Generating QR Code and writing NFC...
QR Code generated successfully
NFC write completed
```