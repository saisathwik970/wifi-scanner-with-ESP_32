# ESP32 Wi-Fi Scanner & Web Server 📡

A simple IoT project using the **ESP32 DevKit V1 (CP2102)** to scan nearby 2.4 GHz Wi-Fi networks and display their details through a locally hosted web dashboard.

The ESP32 creates its own Wi-Fi hotspot, allowing users to connect directly from a smartphone or computer without requiring an external router or internet connection.

## 🚀 Features

- 📶 Scans nearby 2.4 GHz Wi-Fi networks.
- 🌐 Hosts a web server directly on ESP32.
- 📱 Access dashboard using mobile or desktop browsers.
- 📊 Displays Wi-Fi SSID (network name).
- 📡 Shows signal strength in dBm (RSSI).
- 🔒 Identifies open and secured networks.
- 🔄 Scan networks on demand.
- 📡 Works in standalone Wi-Fi Access Point mode.

## 🛠️ Hardware Requirements

- ESP32 DevKit V1 development board
- CP2102 USB-to-UART converter
- USB data cable
- Computer with Arduino IDE

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- ESP32 WiFi Library
- ESP32 WebServer Library

*Note: WiFi.h and WebServer.h are included with the ESP32 Arduino core.*

## ⚙️ Installation

1. Install Arduino IDE.
2. Install ESP32 board support using Boards Manager.
3. Connect ESP32 DevKit V1 to your computer.
4. Select **ESP32 Dev Module**.
5. Select the correct COM port.
6. Open the project `.ino` file.
7. Upload the code to your ESP32.

## 📡 Wi-Fi Configuration

After uploading, the ESP32 creates its own Wi-Fi hotspot.

| Setting | Value |
|---|---|
| Wi-Fi Name | ESP32_Scanner |
| Password | 12345678 |
| IP Address | 192.168.4.1 |
| Web Server Port | 80 |

## 🌐 How to Use

1. Power on the ESP32.
2. Open Wi-Fi settings on your smartphone or computer.
3. Connect to `ESP32_Scanner`.
4. Enter password `12345678`.
5. Open your browser.
6. Visit `http://192.168.4.1`.
7. Click **Scan Networks** to discover nearby Wi-Fi networks.

## 📊 Dashboard Information

The web dashboard displays:

| Parameter | Description |
|---|---|
| SSID | Wi-Fi network name |
| RSSI | Received signal strength in dBm |
| Security | Open or secured network |

## 🔧 Technology Stack

- **Microcontroller:** ESP32
- **Programming Language:** C++
- **Framework:** Arduino
- **Networking:** Wi-Fi Access Point + Station Mode
- **Web Server:** ESP32 WebServer
- **Frontend:** HTML, CSS, JavaScript
- **Data Format:** JSON

## 📁 Project Structure

```text
ESP32-WiFi-Scanner/
│
├── ESP32_WiFi_Scanner.ino
├── README.md
└── LICENSE
```

## ⚠️ Limitations

- Scans 2.4 GHz Wi-Fi networks only.
- Does not connect to or access scanned networks.
- Signal strength varies with distance and obstacles.
- Requires the ESP32 to remain powered on.
- Does not provide internet connectivity.

## 🔮 Future Improvements

- Live signal strength monitoring.
- Wi-Fi signal visualization graphs.
- Automatic periodic scanning.
- Improved responsive dashboard UI.
- Network channel information.
- Signal strength indicators.
- Scan history and analytics.

## 🔐 Security & Privacy

This project only discovers publicly broadcast Wi-Fi network information such as SSID, signal strength, and security type. It does not attempt to access, intercept, or compromise other networks.

For deployment, change the default ESP32 hotspot password.

## 👨‍💻 Author

**Mavuduru Sai Sathwik**

GitHub: [@saisathwik970](https://github.com/saisathwik970)

---

⭐ If you find this project useful, consider giving it a star!

**Built with ❤️ using ESP32 and Arduino IDE.**
