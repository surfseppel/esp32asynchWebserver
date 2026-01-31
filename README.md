# ESP32 BME280 Sensor Dashboard

A PlatformIO project for ESP32 that reads environmental data from a BME280 sensor and displays it on a beautiful web dashboard with real-time charts.

## Features

- 🌡️ **Temperature Monitoring** - Real-time temperature readings
- 💧 **Humidity Monitoring** - Current humidity levels
- 📊 **Pressure Monitoring** - Atmospheric pressure measurements
- 📈 **Real-time Charts** - Beautiful animated charts using Chart.js
- 🎨 **Modern UI** - Responsive, glassmorphic design
- 📱 **Mobile Friendly** - Works on all devices

## Hardware Requirements

- ESP32 Development Board
- BME280 Sensor Module
- Jumper wires for connections

## Wiring

Connect the BME280 to the ESP32 as follows:

| BME280 Pin | ESP32 Pin |
|------------|-----------|
| VCC        | 3.3V      |
| GND        | GND       |
| SDA        | GPIO 21   |
| SCL        | GPIO 22   |

**Note:** The BME280 I2C address is typically `0x76` or `0x77`. The code uses `0x76` by default. If your sensor uses `0x77`, change the `BME280_ADDRESS` define in `src/main.cpp`.

## Software Setup

### Prerequisites

- [PlatformIO IDE](https://platformio.org/install/ide?install=vscode) (VS Code extension recommended)
- Or PlatformIO Core CLI

### Installation Steps

1. **Clone or download this project**

2. **Configure WiFi credentials**
   
   Open `src/main.cpp` and update these lines:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```

3. **Upload the project**
   
   - If using PlatformIO IDE: Click the "Upload" button
   - If using CLI: Run `pio run --target upload`

4. **Upload filesystem (SPIFFS)**
   
   - In PlatformIO IDE: Use "Upload Filesystem Image" from the PlatformIO toolbar
   - Or via CLI: Run `pio run --target uploadfs`
   
   **Important:** You must upload the filesystem image to make the web interface accessible!

5. **Open Serial Monitor**
   
   - Set baud rate to 115200
   - You should see the ESP32's IP address printed

6. **Access the Dashboard**
   
   Open a web browser and navigate to the IP address shown in the Serial Monitor (e.g., `http://192.168.1.100`)

## Project Structure

```
esp32asynchWebserver/
├── platformio.ini          # PlatformIO configuration
├── src/
│   └── main.cpp            # Main ESP32 code
├── data/
│   ├── index.html         # Web dashboard HTML
│   └── style.css          # Dashboard styling
└── README.md              # This file
```

## Libraries Used

- **Adafruit BME280 Library** - For sensor communication
- **ESPAsyncWebServer** - Asynchronous web server
- **AsyncTCP** - TCP library for AsyncWebServer
- **Chart.js** (via CDN) - For beautiful real-time charts

## How It Works

1. The ESP32 reads data from the BME280 sensor via I2C
2. An asynchronous web server serves the dashboard HTML/CSS files from SPIFFS
3. The web interface fetches sensor data every 2 seconds via the `/api/data` endpoint
4. Chart.js displays the data in real-time with smooth animations
5. The dashboard shows current values and historical trends

## Customization

### Change Update Interval

In `data/index.html`, modify:
```javascript
setInterval(fetchSensorData, 2000); // Change 2000 to desired milliseconds
```

### Adjust Chart Data Points

In `data/index.html`, modify:
```javascript
const maxDataPoints = 50; // Change to desired number of points
```

### Change Sensor I2C Address

In `src/main.cpp`, modify:
```cpp
#define BME280_ADDRESS 0x76 // Change to 0x77 if needed
```

## Troubleshooting

### Sensor Not Found
- Check wiring connections
- Verify I2C address (try 0x77 instead of 0x76)
- Ensure sensor is powered (3.3V, not 5V)

### Web Page Not Loading
- Make sure you uploaded the filesystem image
- Check Serial Monitor for SPIFFS mount errors
- Verify WiFi connection

### Charts Not Displaying
- Check browser console for errors
- Ensure internet connection (Chart.js loads from CDN)
- For offline use, download Chart.js and serve it from SPIFFS

## License

This project is open source and available for modification and distribution.

## Credits

- Built with PlatformIO
- Uses Adafruit BME280 Library
- Chart visualization powered by Chart.js
