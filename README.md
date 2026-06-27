# Home Automation with ESP32-C3

A robust, ESP32-C3-based home automation project utilizing MQTT (TLS) for remote relay control and ultrasonic-based water level monitoring. Designed for the compact **ESP32-C3 Super Mini** development board.

---

## 📂 Project Architecture & Components

The codebase consists of two independent firmware files running on ESP32-C3 microcontrollers:

### 1. 🔌 Relay Control (`relay_switches.ino`)
Manages a 4-channel relay module to switch home appliances on/off remotely via MQTT messages.
* **Microcontroller**: ESP32-C3 Super Mini
* **Default Pins**: 
  * **Relay 1**: `GPIO 2`
  * **Relay 2**: `GPIO 3`
  * **Relay 3**: `GPIO 4`
  * **Relay 4**: `GPIO 5`
* **MQTT Subscription Topics**:
  * `home/esp32/ESP32-C3-002/relay/1`
  * `home/esp32/ESP32-C3-002/relay/2`
  * `home/esp32/ESP32-C3-002/relay/3`
  * `home/esp32/ESP32-C3-002/relay/4`
* **Supported Commands**:
  * Send `1` or `ON` to turn a relay **ON** (sets GPIO pin `HIGH`).
  * Send `0` or `OFF` to turn a relay **OFF** (sets GPIO pin `LOW`).

### 🚰 2. Water Level Detection (`water_level_detection.ino`)
Measures water level inside a tank using an ultrasonic sensor and publishes telemetry data periodically.
* **Microcontroller**: ESP32-C3 Super Mini
* **Sensor**: HC-SR04, JSN-SR04T, or compatible ultrasonic distance sensor.
* **Default Pins**: 
  * **Trigger (TRIG)**: `GPIO 6`
  * **Echo (ECHO)**: `GPIO 7`
* **Features**:
  * **WiFi Scanner**: Scans and logs surrounding networks to serial output during startup/reconnect to aid troubleshooting.
  * **Filtered Reading**: Computes average of multiple readings to reduce noise/jitter and ignores outlier values.
  * **Telemetry**: Computes fill percentage based on customized tank properties.
* **MQTT Publish Topic**: `home/esp32/ESP32-C3-005/waterlevel`
* **Payload Format (JSON)**:
  ```json
  {
    "distance": 120.5,
    "waterLevel": 110.0,
    "percentage": 55.0
  }
  ```

---

## 🛠️ Hardware Specifications & Customization

### Ultrasonic Tank Configuration
Customize the following macros in `water_level_detection.ino` to fit your physical water tank setup:
```cpp
#define TANK_HEIGHT_CM 200    // The physical height/depth of your water tank in centimeters
#define SENSOR_OFFSET_CM 30   // Distance from the sensor face to the maximum possible water level
```

---

## 📦 Dependencies & Libraries

To compile and upload these sketches, make sure you have the following installed in your development environment:

1. **Arduino IDE**: [Download here](https://www.arduino.cc/en/software) (Version 2.0+ recommended).
2. **ESP32 Board Package**:
   * Open Arduino IDE, go to **File > Preferences**.
   * Add the following URL to *Additional Boards Manager URLs*:
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_dev_index.json`
   * Go to **Tools > Board > Boards Manager**, search for `esp32` by **Espressif Systems** and install it.
3. **Libraries**:
   * **PubSubClient** by Nick O'Leary (Install via Arduino Library Manager).
   * **WiFi** and **WiFiClientSecure** (Included in the ESP32 board package).

---

## 🚀 Setup & Deployment

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/balavignesh-arunachala-krishnan/Home-automation-ESP32.git
   ```
2. **Configure Credentials**:
   Open both `.ino` files and update your local credentials:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";

   // HiveMQ Cloud or MQTT Broker Credentials
   const char* mqtt_server = "your-broker-address.hivemq.cloud";
   const int mqtt_port = 8883; // Default TLS port for HiveMQ Cloud
   const char* mqtt_user = "your_username";
   const char* mqtt_pass = "your_password";
   ```
3. **Upload to Hardware**:
   * Connect your ESP32-C3 Super Mini.
   * Under **Tools > Board**, select **ESP32C3 Dev Module** (or your specific ESP32-C3 board model).
   * Select the active serial port.
   * Click **Upload**.
