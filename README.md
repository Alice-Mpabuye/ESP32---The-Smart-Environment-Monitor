
An IoT-based environment monitoring system which uses ESP32, DHT11 and OLED display.
This system will detect the temperature and humidity inside a room using DHT11 sensor and display the result on OLED screen in real time.
The code has been written using Arduino framework for the ESP32 microcontroller.

### 📌 Project Overview

The ESP32 module collects data from a DHT11 sensor every two seconds, checks whether the data are correct, calculates the heat Index, and draws the results on a SSD1305 OLED screen; in case of failure in data collection, an error is displayed on the screen instead of the wrong values.

Here is a list of the communication techniques employed in this project:

- **DHT11** -> **ESP32**: the sensor communicates using a proprietary one-wire protocol using microsecond timing (processed by the Adafruit DHT library).
    
- **ESP32** -> **OLED**: the display communicates via **I2C** interface (2 wires: SDA and SCL, device address `0x3C`).
    
## ✨ Features

- 🌡️ Temperature (°C and °F) real-time monitoring 
- 💧 Humidity real-time monitoring
- 🥵Heat Index computation
- ⚠️ If the sensor reading is invalid, an error message appears on the display (`isnan` test)
- 2 second refresh rate (matching the DHT11 capabilities)

## 🧰 Components Used

| Component                                                     | Purpose                        |
| ------------------------------------------------------------- | ------------------------------ |
| ELEGOO ESP32 development board (ESP32-D0WD-V3, USB-C, CP2102) | Main microcontroller           |
| DHT11 module                                                  | Temperature & humidity sensing |
| 0.96" OLED display (SSD1306, 128x64, I2C)                     | Visual display                 |
| Breadboard +jumper wires                                      | Prototyping                    |

## 🔌 Pin Connections

| Component | Module pin | ESP32 pin     |
| --------- | ---------- | ------------- |
| DHT11     | VCC        | 3V3           |
| DHT11     | GNG        | GNG           |
| DHT11     | DATA       | GPIO 4 (D4)   |
| OLED      | VCC        | 3V3           |
| OLED      | GNG        | GNG           |
| OLED      | SDA        | GPIO 21 (D21) |
| OLED      | SCL        | GPIO 22 (D22) |
The OLED I2C address is `0x3c`. Everything runs at 3.3V

## ⚙️ Working Principle

```
DHT11 Sensor
	 |
(single wire)    
	 ↓
   ESP32
     |
   (I2C)
     ↓
   OLED
  Display

```

### Working Steps
1. DHT11 sensor is used to detect temperature and humidity.
2. Sensor values are read using ESP32 with `readHumidity` and `readTemperature`.
3. These values are checked using `isnan()`. In case of an error, an error message will be printed.
4. In other case, heat index will be calculated and everything will be written into the buffer.
5. `display.display()` function will push data from the buffer into OLED via I2C.
6. Loop waits for 2 seconds and repeats.

## 📚Libraries

- DHT sensor library (Adafruit)
- Adafruit Unified Sensor
- Adafruit SSD1306
- Adafruit GFX Library

## 📸 Project Pictures

![Description](./images/montage.jpg)

![The image of the display](./images/screen.jpg)
## 🛠️ Technologies Used

- **C++ / Arduino**
- **ESP32**
- I2C, single-wire sensor protocol
- DHT11, SSD1306 OLED 

## 📁 Project Structure

```
ESP32-Smart-Environment-Monitor/
│
├── The_Smart_Environment_Monitor.ino
├── README.md
│
└── images/
    ├── montage.jpg
    └── screen.jpg
```

## 🚀 Future Improvements

- Use of `millis()` in place of `delay()`
- Increased font size and cleaner display for the temperature 
- Button to toggle between °C and °F
- LED/buzzer indication upon reaching the temperature limit
- WiFi : data will be sent to a local webpage
- The limitation here would be the accuracy of the DHT11 sensor, which is ±2 °C and ±5 % humidity

## 🎯 Learning Outcomes

- Flashing and debugging an ESP32 with the Arduino IDE (drivers, COM ports, data vs. charge-only USB cables)
- Reading a sensor datasheet and respecting its sampling rate
- How I2C works: addresses, SDA/SCL, pull-up resistors. My OLED answers at `0x3C` and not `0x3D`
- Choosing safe GPIO pins (avoiding GPIO 2, which is tied to the onboard LED and boot behavior)
- The display buffer: drawing functions only change memory until `display()` is called
- Handling sensor failures instead of showing invalid data

### 👩‍💻 Author

Alice Mpabuye GitHub | Linkedln