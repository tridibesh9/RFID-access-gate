># ESP32 RFID Gate Authentication Firmware

This is the complete firmware for the ESP32-based RFID gate authentication system. The firmware communicates with the Node.js backend server to authenticate RFID tags and control gate access.

## Features

- **WiFi Connectivity**: Automatic connection and reconnection to WiFi network
- **RFID Reading**: MFRC522 RFID reader integration with debouncing
- **HTTP API Communication**: RESTful API communication with backend server
- **Gate Control**: Smooth servo motor control for gate operation
- **Visual Feedback**: RGB LED status indicators
- **Audio Feedback**: Buzzer for different events
- **Modular Architecture**: Clean, maintainable C++ code structure
- **Error Handling**: Comprehensive error detection and recovery
- **Watchdog Timer**: Automatic recovery from crashes
- **Debug Logging**: Detailed serial output for troubleshooting

---

## Hardware Requirements

### Components Needed

1. **ESP32 Development Board** (ESP32-DevKit or similar)
2. **MFRC522 RFID Reader Module**
3. **SG90 Servo Motor** (or similar 180° servo)
4. **LEDs** (3x - Red, Green, Blue)
5. **Active Buzzer** or Piezo Speaker
6. **Resistors** (3x 220Ω for LEDs)
7. **RFID Tags/Cards** (13.56MHz Mifare compatible)
8. **Breadboard and Jumper Wires**
9. **5V Power Supply** (USB or external, minimum 2A recommended)

### Optional Components

- **16x2 LCD Display with I2C Module** (for local status display)
- **Push Buttons** (for manual control)
- **External Antenna** (for better WiFi signal)

---

## Hardware Setup

### Pin Connections

#### MFRC522 RFID Reader (SPI)

| MFRC522 Pin | ESP32 Pin | Description |
|-------------|-----------|-------------|
| SDA (SS)    | GPIO 21   | Chip Select |
| SCK         | GPIO 18   | SPI Clock |
| MOSI        | GPIO 23   | Master Out Slave In |
| MISO        | GPIO 19   | Master In Slave Out |
| IRQ         | Not Connected | Not used |
| GND         | GND       | Ground |
| RST         | GPIO 22   | Reset |
| 3.3V        | 3.3V      | Power (3.3V only!) |

⚠️ **IMPORTANT**: The MFRC522 operates at 3.3V. Do NOT connect to 5V!

#### Servo Motor

| Servo Wire | ESP32 Pin | Description |
|------------|-----------|-------------|
| Signal (Orange/Yellow) | GPIO 13 | PWM Control |
| VCC (Red) | 5V | Power (use external 5V if needed) |
| GND (Brown/Black) | GND | Ground |

⚠️ **IMPORTANT**: Servos can draw significant current. If your ESP32 resets or behaves erratically, power the servo from an external 5V source.

#### LEDs (with 220Ω resistors)

| LED | ESP32 Pin | Description |
|-----|-----------|-------------|
| Red LED (Anode) | GPIO 25 → 220Ω → LED → GND | Access Denied |
| Green LED (Anode) | GPIO 26 → 220Ω → LED → GND | Access Granted |
| Blue LED (Anode) | GPIO 27 → 220Ω → LED → GND | Idle/Waiting |

#### Buzzer

| Buzzer Pin | ESP32 Pin | Description |
|------------|-----------|-------------|
| Positive (+) | GPIO 14 | Control Signal |
| Negative (-) | GND | Ground |

### Wiring Diagram (Text-Based)

```
                               ESP32
                          ┌───────────┐
                          │           │
   MFRC522                │  GPIO 21  ├───── SDA (RFID)
   ┌────────┐            │  GPIO 18  ├───── SCK (RFID)
   │        ├─SDA────────┤  GPIO 23  ├───── MOSI (RFID)
   │        ├─SCK────────┤  GPIO 19  ├───── MISO (RFID)
   │        ├─MOSI───────┤  GPIO 22  ├───── RST (RFID)
   │        ├─MISO───────┤           │
   │        ├─RST────────┤  GPIO 13  ├───── Servo Signal
   │        │            │           │
   │  3.3V  ├────────────┤  GPIO 25  ├───220Ω───LED(Red)───GND
   │  GND   ├────────────┤  GPIO 26  ├───220Ω───LED(Green)─GND
   └────────┘            │  GPIO 27  ├───220Ω───LED(Blue)──GND
                          │  GPIO 14  ├───── Buzzer+ (Buzzer- to GND)
   Servo                 │           │
   ┌────┐                │   5V      ├───── Servo VCC (Red)
   │ ◯◯◯├─Signal─────────┤   GND     ├───── GND (Common Ground)
   └────┘                │   3.3V    ├───── MFRC522 VCC
                          └───────────┘
```

---

## Software Setup

### Step 1: Install Development Tools

#### Install Visual Studio Code

1. Download VS Code from: https://code.visualstudio.com/
2. Install VS Code following the installer instructions

#### Install PlatformIO Extension

1. Open VS Code
2. Click on the **Extensions** icon in the left sidebar (or press `Ctrl+Shift+X`)
3. Search for **"PlatformIO IDE"**
4. Click **Install**
5. Wait for installation to complete (may take a few minutes)
6. Restart VS Code if prompted

### Step 2: Open the Firmware Project

1. In VS Code, click **File → Open Folder...**
2. Navigate to the `firmware` directory of this project
3. Click **Select Folder**
4. PlatformIO will automatically detect the `platformio.ini` file
5. PlatformIO will download and install all required libraries (this may take several minutes on first run)

You should see the PlatformIO icon in the left sidebar when the project is loaded.

### Step 3: Install USB Drivers (if needed)

#### Windows Users

If your computer doesn't recognize the ESP32:

1. Download CP210x drivers: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
2. Install the driver
3. Restart your computer

#### Linux Users

Add your user to the `dialout` group:

```bash
sudo usermod -a -G dialout $USER
```

Log out and log back in for changes to take effect.

---

## Configuration

### Step 1: Start the Backend Server

Before configuring the ESP32, make sure your Node.js server is running:

```bash
cd ..  # Go to project root
npm start
```

The server should display:
```
✅ MongoDB Connected
🚀 Server running in development mode
🌐 Server listening on port 8080
```

### Step 2: Find Your Server's IP Address

You need to find the local IP address of the computer running the server.

#### Windows

1. Open Command Prompt (cmd)
2. Type: `ipconfig`
3. Look for "IPv4 Address" under your active network adapter
4. Example: `192.168.1.10`

#### macOS

1. Open Terminal
2. Type: `ifconfig | grep "inet "`
3. Look for an IP address like `192.168.1.10`

Or use the GUI:
- System Preferences → Network → Select your connection → The IP is shown

#### Linux

1. Open Terminal
2. Type: `ip a` or `ifconfig`
3. Look for `inet` under your network interface (eth0, wlan0, etc.)
4. Example: `inet 192.168.1.10`

### Step 3: Configure WiFi and Server Settings

1. Open the file `firmware/src/config.h` in VS Code
2. Update the following settings:

```cpp
// WiFi credentials
const char* WIFI_SSID = "YourWiFiNetworkName";  // ← Change this
const char* WIFI_PASS = "YourWiFiPassword";     // ← Change this

// API server host
const char* API_HOST = "http://192.168.1.10:8080";  // ← Change this IP
```

**Important Notes:**
- Replace `YourWiFiNetworkName` with your actual WiFi network name
- Replace `YourWiFiPassword` with your actual WiFi password
- Replace `192.168.1.10` with the IP address you found in Step 2
- Keep the `http://` prefix and `:8080` port number
- Ensure your ESP32 and server are on the same WiFi network

### Step 4: Adjust Hardware Pin Assignments (if needed)

If you're using different GPIO pins, update the pin definitions in `config.h`:

```cpp
// RFID Reader pins
#define RFID_SDA_PIN    21
#define RFID_SCK_PIN    18
// ... etc

// Servo pin
#define SERVO_PIN       13

// LED pins
#define LED_RED_PIN     25
#define LED_GREEN_PIN   26
#define LED_BLUE_PIN    27

// Buzzer pin
#define BUZZER_PIN      14
```

### Step 5: Adjust Gate Angles (if needed)

Calibrate the servo angles for your physical gate:

```cpp
#define GATE_CLOSED_ANGLE   0     // Adjust this (0-180)
#define GATE_OPEN_ANGLE     90    // Adjust this (0-180)
```

---

## Uploading the Firmware

### Step 1: Connect ESP32 to Computer

1. Connect your ESP32 to your computer using a USB cable
2. Make sure the ESP32 is powered on (LED should light up)

### Step 2: Select Upload Port (if needed)

1. In VS Code, click the **PlatformIO icon** in the left sidebar
2. Under **Project Tasks**, expand your environment (esp32dev)
3. If the auto-detected port is incorrect, edit `platformio.ini`:

```ini
upload_port = /dev/ttyUSB0  # Linux/Mac
# OR
upload_port = COM3          # Windows
```

### Step 3: Build and Upload

1. In VS Code, look at the bottom status bar
2. Click the **Upload** button (→ arrow icon)
   - Alternatively: `Ctrl+Alt+U` or use PlatformIO menu → Upload

3. PlatformIO will:
   - Compile the code
   - Upload it to the ESP32
   - Display progress in the terminal

4. Wait for "SUCCESS" message

### Step 4: Open Serial Monitor

1. Click the **Serial Monitor** button (🔌 plug icon) in the bottom status bar
   - Alternatively: `Ctrl+Alt+S` or use PlatformIO menu → Serial Monitor

2. You should see the startup messages:

```
╔═══════════════════════════════════════════════════════════╗
║        RFID GATE AUTHENTICATION SYSTEM                    ║
║        ESP32 Firmware                                     ║
╚═══════════════════════════════════════════════════════════╝

 Firmware Version: 1.0.0
 Device Name:      ESP32_RFID_GATE_001

╔═══════════════════════════════════════╗
║    WiFi Manager Initialization        ║
╚═══════════════════════════════════════╝
✓ WiFi module initialized
Connecting to WiFi...
✓ WiFi connected successfully!
...
```

---

## Testing the System

### Test 1: Power-On Self-Test

When you power on the ESP32, it should:

1. ✅ Print startup banner to serial monitor
2. ✅ Connect to WiFi
3. ✅ Ping the server
4. ✅ Initialize RFID reader
5. ✅ Test LEDs (Red → Green → Blue)
6. ✅ Test buzzer (two beeps)
7. ✅ Show blue LED (idle state)

### Test 2: Add a Test User to Database

Before testing RFID authentication, add a user to the database:

**Method 1: Using curl**

```bash
curl -X POST http://localhost:8080/api/admin/users \
  -H "Content-Type: application/json" \
  -d '{
    "name": "John Doe",
    "uid": "04 A1 B2 C3",
    "status": "active",
    "department": "Engineering"
  }'
```

**Method 2: Using Postman**

Import the `RFID_Gate_API.postman_collection.json` file and use the "Create User" endpoint.

**Finding Your RFID Card UID:**

1. Scan any RFID card with the ESP32
2. Look at the Serial Monitor output:
```
╔═══════════════════════════════════════╗
║         RFID Card Detected            ║
╚═══════════════════════════════════════╝
UID:       04 A1 B2 C3
```
3. Copy this UID and use it when creating the user

### Test 3: RFID Authentication

1. **Scan an authorized card**:
   - Place your RFID card near the reader
   - You should see:
     - Serial Monitor: "✓ ACCESS GRANTED - Welcome, John Doe!"
     - Green LED lights up
     - Two success beeps
     - Gate opens for 5 seconds
     - Gate closes
     - Returns to blue LED (idle)

2. **Scan an unauthorized card**:
   - Scan a card that's NOT in the database
   - You should see:
     - Serial Monitor: "✗ ACCESS DENIED - User not found"
     - Red LED flashes 5 times
     - One long error beep
     - Red LED stays on for 2 seconds
     - Returns to blue LED (idle)

### Test 4: Server Logs

Check the backend server logs. You should see:

```
[2024-01-15T10:30:00.000Z] POST /api/check-in
🔍 Check-in attempt - UID: 04 A1 B2 C3, Entry Point: MainGate
✅ Access authorized - Welcome John Doe!
```

---

## Troubleshooting

### Problem: ESP32 won't connect to WiFi

**Symptoms**: Stuck on "Connecting to WiFi..."

**Solutions**:
1. Double-check WiFi SSID and password in `config.h` (case-sensitive!)
2. Ensure your WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
3. Check if WiFi network is within range
4. Try restarting your router
5. Check Serial Monitor for error messages

### Problem: RFID reader not detected

**Symptoms**: "✗ RFID reader not detected! Check wiring."

**Solutions**:
1. Verify all MFRC522 connections
2. Ensure MFRC522 is powered with 3.3V (NOT 5V!)
3. Check for loose wires on breadboard
4. Try a different MFRC522 module (some are faulty)
5. Verify SPI pins in `config.h` match your wiring

### Problem: Server connection fails

**Symptoms**: "✗ Server health check failed!"

**Solutions**:
1. Ensure backend server is running (`npm start`)
2. Verify server IP address in `config.h` is correct
3. Ping the server from your computer: `ping 192.168.1.10`
4. Check if ESP32 and server are on the same network
5. Temporarily disable firewall on server computer
6. Check server logs for errors

### Problem: Servo doesn't move / ESP32 resets when servo moves

**Symptoms**: Gate doesn't open, or ESP32 restarts

**Solutions**:
1. Servo draws too much current - use external 5V power supply
2. Connect external power supply GND to ESP32 GND (common ground)
3. Use a capacitor (100µF) across servo power pins
4. Adjust `GATE_OPEN_ANGLE` and `GATE_CLOSED_ANGLE` in `config.h`

### Problem: LEDs don't light up

**Symptoms**: No LED activity

**Solutions**:
1. Check LED polarity (long leg = anode/positive)
2. Verify 220Ω resistors are in place
3. Test LEDs directly with 3.3V to confirm they work
4. Check GPIO pins in `config.h`

### Problem: Buzzer doesn't work

**Symptoms**: No sound from buzzer

**Solutions**:
1. Verify buzzer polarity (if using active buzzer)
2. Try a different GPIO pin
3. Test buzzer directly with 3.3V
4. Check if buzzer is active or passive (code assumes active)

### Problem: Serial Monitor shows gibberish

**Symptoms**: Unreadable characters

**Solutions**:
1. Check baud rate is set to **115200** in Serial Monitor
2. Press the **EN/RST** button on ESP32 to restart
3. Close and reopen Serial Monitor

### Problem: Card reads multiple times (double-scanning)

**Symptoms**: One scan triggers multiple authentications

**Solutions**:
1. Increase `RFID_DEBOUNCE_TIME` in `config.h` (default 2000ms)
2. Remove card immediately after first beep
3. This is normal behavior - debouncing prevents this

---

## Advanced Configuration

### Enabling LCD Display

To add a 16x2 I2C LCD display:

1. Uncomment in `config.h`:
```cpp
#define ENABLE_LCD_DISPLAY
```

2. Uncomment in `platformio.ini`:
```ini
marcoschwartz/LiquidCrystal_I2C @ ^1.1.4
```

3. Connect LCD:
   - SDA → GPIO 21
   - SCL → GPIO 22
   - VCC → 5V
   - GND → GND

### Enabling OTA Updates

To enable Over-The-Air firmware updates:

1. In `config.h`:
```cpp
#define ENABLE_OTA_UPDATES true
```

2. Upload firmware once via USB
3. Future uploads can be done wirelessly via PlatformIO

### Adjusting Gate Open Duration

Change how long the gate stays open:

```cpp
#define GATE_OPEN_DURATION  5000  // milliseconds (5 seconds)
```

### Anti-Passback

Prevent the same card from being scanned twice in a row:

```cpp
#define ENABLE_ANTI_PASSBACK    true
#define ANTI_PASSBACK_TIMEOUT   60000  // 1 minute
```

---

## File Structure

```
firmware/
├── src/
│   ├── main.cpp                # Main application logic
│   ├── config.h               # Configuration settings
│   ├── WifiManager.h/cpp      # WiFi connectivity
│   ├── RfidReader.h/cpp       # RFID reader control
│   ├── ApiClient.h/cpp        # HTTP API communication
│   ├── GateController.h/cpp   # Servo motor control
│   └── FeedbackController.h/cpp # LEDs and buzzer
├── platformio.ini             # PlatformIO configuration
└── README.md                  # This file
```

---

## Debugging Tips

### Enable Verbose Logging

In `config.h`:
```cpp
#define ENABLE_SERIAL_DEBUG true
```

### Monitor WiFi Signal Strength

Check RSSI in Serial Monitor:
```
RSSI: -45 dBm  (Excellent)
RSSI: -67 dBm  (Good)
RSSI: -75 dBm  (Fair)
RSSI: -85 dBm  (Poor)
```

Move ESP32 closer to router if signal is weak.

### Test Individual Components

Uncomment these lines in `main.cpp` setup():
```cpp
// Test feedback
feedback.testFeedback();

// Test gate
gateController.testGate();

// Test RFID
rfidReader.selfTest();
```

---

## Performance Optimization

### Reduce Startup Time

Comment out component tests in `main.cpp`:
```cpp
// feedback.testFeedback();  // Skip this
```

### Reduce Power Consumption

Enable power saving in `config.h`:
```cpp
#define ENABLE_POWER_SAVING true
```

### Faster WiFi Connection

Reduce timeout:
```cpp
#define WIFI_TIMEOUT_MS 10000  // 10 seconds instead of 20
```

---

## Security Considerations

⚠️ **Important Security Notes**:

1. **WiFi Credentials**: Stored in plain text in `config.h`
   - Consider using ESP32 Preferences library for encrypted storage
   - Don't commit `config.h` with real credentials to public repositories

2. **HTTP (not HTTPS)**: Communication is unencrypted
   - For production, implement HTTPS
   - Use certificates for server verification

3. **No Authentication**: ESP32 doesn't authenticate to server
   - Consider adding API keys or device tokens

4. **Physical Security**: ESP32 is accessible
   - Protect from tampering in production deployment

---

## Future Enhancements

Ideas for extending functionality:

- [ ] Add exit gate sensor for automatic checkout
- [ ] Implement offline mode with local whitelist cache
- [ ] Add temperature sensor for monitoring
- [ ] Display user photos on LCD/OLED
- [ ] Multi-gate support (multiple servos)
- [ ] Bluetooth configuration via mobile app
- [ ] Solar power support with battery monitoring
- [ ] Integration with access control systems (Wiegand)
- [ ] Face recognition via ESP32-CAM module
- [ ] Voice announcements via DFPlayer Mini

---

## Bill of Materials (BOM)

| Component | Quantity | Approx. Price (USD) |
|-----------|----------|---------------------|
| ESP32 DevKit | 1 | $6-10 |
| MFRC522 RFID Reader | 1 | $3-5 |
| RFID Cards/Tags | 5-10 | $5-10 |
| SG90 Servo Motor | 1 | $2-4 |
| LEDs (Red/Green/Blue) | 3 | $0.50 |
| Active Buzzer | 1 | $1 |
| 220Ω Resistors | 3 | $0.30 |
| Breadboard | 1 | $3-5 |
| Jumper Wires | 20-30 | $2-5 |
| USB Cable | 1 | $2-5 |
| **Total** | | **~$25-45** |

---

## Additional Resources

### Documentation

- [ESP32 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- [MFRC522 Datasheet](https://www.nxp.com/docs/en/data-sheet/MFRC522.pdf)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [Arduino-ESP32 Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)

### Libraries Used

- **MFRC522** by miguelbalboa - RFID library
- **ArduinoJson** by Benoit Blanchon - JSON parsing
- **ESP32Servo** by madhephaestus - Servo control
- **WiFi** - Built-in ESP32 WiFi library
- **HTTPClient** - Built-in HTTP client

### Support

For issues and questions:
- Check the troubleshooting section above
- Review server logs and ESP32 serial output
- Open an issue on the project repository

---

## License

This firmware is part of the RFID Gate Authentication System project.

---

**Happy Building!** 🚀🔧

If you found this helpful, please consider starring the repository!
