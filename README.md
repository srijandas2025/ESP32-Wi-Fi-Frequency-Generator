# ESP32-Wi-Fi-Frequency-Generator
The ESP32 Wi-Fi Frequency Generator is an experimental hardware project that uses the ESP32-WROOM-32's built-in LEDC hardware PWM peripheral to generate square-wave signals.  It creates its own Wi-Fi access point and hosts a web-based dashboard. Users can connect using a smartphone, laptop control the signal generator directly through a browser.
# ⚡ ESP32 Wi-Fi Frequency Generator

### A Browser-Controlled PWM Signal Generator Using ESP32-WROOM-32

\<p align="center">   \<img src="images/project-banner.jpg" width="800" alt="ESP32 Wi-Fi Frequency Generator"> \</p>

\<p align="center">   \<b>Turn an ESP32 into a Wi-Fi-controlled frequency generator!\</b>   \<br>   Generate PWM signals, experiment with different frequencies, adjust duty cycles, and visualize waveforms using an oscilloscope — all from a web browser. \</p>

---

## 🚀 Project Overview

What if you could turn a simple ESP32 development board into a small programmable signal generator without purchasing an expensive signal generator?

That's exactly what this project explores!

The **ESP32 Wi-Fi Frequency Generator** is an experimental hardware project that uses the ESP32-WROOM-32's built-in LEDC hardware PWM peripheral to generate square-wave signals.

It creates its own Wi-Fi access point and hosts a web-based dashboard. Users can connect using a smartphone, laptop, or tablet and control the signal generator directly through a browser.

No dedicated mobile application, external display, or complicated control interface is required.

Just connect, open the dashboard, configure your parameters, and observe the waveform on an oscilloscope!

## ✨ Key Features

- 📡 **Wireless Control:** ESP32 creates its own Wi-Fi hotspot.
- 🌐 **Web-Based Dashboard:** Control everything through a browser.
- 🔌 **GPIO Selection:** Select from multiple supported ESP32 output pins.
- ⚡ **Adjustable Frequency:** Configure output frequency from 1 Hz up to a requested 40 MHz.
- 📊 **Adjustable Duty Cycle:** Change PWM duty cycle from 0% to 100%.
- ▶️ **Start/Stop Control:** Enable or disable waveform generation.
- 🧠 **Hardware PWM:** Uses the ESP32 LEDC peripheral instead of software-based signal generation.
- 🔧 **Automatic Resolution:** Adjusts PWM resolution according to the requested frequency.
- 📱 **Cross-Platform:** Works with smartphones, laptops, and tablets.

> **Experimental note:** 40 MHz is the configured upper request limit, not a guaranteed achievable or accurately measurable output. Actual performance depends on LEDC clock configuration, peripheral limitations, GPIO characteristics, and measurement equipment.

---

## 🖥️ Web Dashboard

The dashboard provides a simple interface for controlling the ESP32.

### Available Controls

| Control           | Description                                        |
| ----------------- | -------------------------------------------------- |
| GPIO Selection    | Select the desired output pin                      |
| Frequency Input   | Enter the desired frequency                        |
| Frequency Unit    | Choose Hz, kHz, or MHz                             |
| Duty Cycle Slider | Adjust duty cycle between 0% and 100%              |
| Start Generator   | Start PWM generation                               |
| Stop Generator    | Stop the output signal                             |
| Generator Status  | Display current configuration and operating status |

### Dashboard Preview

Add your dashboard screenshot here:



---

## ⚙️ How Does It Work?

The project combines three major technologies:

### 1. ESP32 LEDC Hardware PWM

The ESP32 includes a dedicated peripheral called LEDC (LED Control).

Although originally designed for LED brightness control, it can also generate PWM signals.

PWM stands for **Pulse Width Modulation**.

A PWM signal is a digital waveform that periodically switches between HIGH and LOW states.

Two important parameters define the waveform:

**Frequency (f):**

The number of complete cycles generated per second.

[
f=\frac{1}{T}
]

Where:

- f = Frequency in Hertz
- T = Time period in seconds

**Duty Cycle:**

The percentage of one complete cycle during which the signal remains HIGH.

[
Duty\ Cycle=\frac{T\_{ON}}{T}\times100
]

For example:

- 25% duty cycle: Signal remains HIGH for 25% of the period.
- 50% duty cycle: Signal remains HIGH for half of the period.
- 75% duty cycle: Signal remains HIGH for 75% of the period.

### 2. Wi-Fi Access Point

The ESP32 operates in Wi-Fi Access Point mode.

It creates its own wireless network:

| Parameter  | Value               |
| ---------- | ------------------- |
| SSID       | ESP32_FREQUENCY_LAB |
| Password   | 12345678            |
| IP Address | 192.168.4.1         |

Connect your device to this network and access the dashboard through:

`http://192.168.4.1`

No external Wi-Fi router or internet connection is required.

### 3. Embedded Web Server

The ESP32 hosts an HTTP web server using Arduino's `WebServer` library.

The dashboard is built using:

- HTML – Webpage structure
- CSS – Dashboard styling
- JavaScript – User interaction and communication
- HTTP – Communication between the browser and ESP32

When a user changes the frequency, duty cycle, or GPIO, JavaScript sends the updated parameters to the ESP32 through an HTTP request.

The ESP32 processes the request and configures its LEDC peripheral accordingly.

---

## 🔌 Hardware Requirements

| Component             | Purpose                                |
| --------------------- | -------------------------------------- |
| ESP32-WROOM-32 DevKit | Main controller and PWM generator      |
| DSO 510 Oscilloscope  | Waveform visualization and measurement |
| USB Cable             | Programming and power supply           |
| Jumper Wires          | Signal and ground connections          |

### GPIO Pin Configuration

The current firmware provides these selectable output pins:

`GPIO 4, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33`

These pins are selected for output use on the classic ESP32-WROOM-32.

Avoid GPIO 6–11 because they are connected to the onboard SPI flash.

GPIO 34–39 are input-only.

---

## 📐 Circuit Connection

Connect the ESP32 to your oscilloscope as follows:

| ESP32   | DSO 510      |
| ------- | ------------ |
| GPIO 18 | Probe Tip    |
| GND     | Probe Ground |

**Important:**

- ESP32 GPIO operates at 3.3V logic.
- Never apply 5V directly to an ESP32 GPIO.
- Use a common ground between the ESP32 and oscilloscope.
- Select the correct oscilloscope probe attenuation.
- Use short connections to minimize signal distortion.

### Connection Diagram



---

## 🛠️ Installation & Setup

### Step 1: Install Arduino IDE

Download Arduino IDE:

[https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)

### Step 2: Install ESP32 Board Support

Install the ESP32 board package using Boards Manager.

Select:

`ESP32 Dev Module`

### Step 3: Upload the Firmware

1. Clone or download this repository.
2. Open the `.ino` file in Arduino IDE.
3. Connect your ESP32 using USB.
4. Select the correct COM port.
5. Upload the firmware.

**Software compatibility:** The current firmware uses the Arduino-ESP32 Core 3.x LEDC API.

### Step 4: Connect to Wi-Fi

After uploading, open the Serial Monitor at 115200 baud.

Connect your device to:

- Wi-Fi: `ESP32_FREQUENCY_LAB`
- Password: `12345678`

### Step 5: Open the Dashboard

Open your browser and visit:

`http://192.168.4.1`

Your wireless frequency generator is ready!

---

## 📊 Frequency Experiments

One of the main objectives of this project is to investigate the signal-generation capabilities of the ESP32.

Suggested test frequencies:

| Test | Requested Frequency | Duty Cycle |
| ---- | ------------------: | ---------: |
| 01   |               1 kHz |        50% |
| 02   |              10 kHz |        50% |
| 03   |             100 kHz |        50% |
| 04   |             500 kHz |        50% |
| 05   |               1 MHz |        50% |
| 06   |               2 MHz |        50% |
| 07   |               5 MHz |        50% |
| 08   |              10 MHz |        50% |
| 09   |              20 MHz |        50% |
| 10   |              40 MHz |        50% |

**Note:** These are experimental targets, not verified measurement results. Record actual oscilloscope readings before claiming a particular maximum frequency.

### Oscilloscope Measurements

Add your experimental photographs here:

| Frequency Test | Oscilloscope Screenshot |
| -------------- | ----------------------- |
| 1 kHz          | Add Image               |
| 100 kHz        | Add Image               |
| 1 MHz          | Add Image               |
| 5 MHz          | Add Image               |
| 10 MHz         | Add Image               |
| Maximum Tested | Add Image               |

---

## 🧠 Understanding Frequency vs. Resolution

An important characteristic of hardware PWM is the relationship between frequency and duty-cycle resolution.

Higher frequencies generally require lower PWM resolution.

For example:

- Higher resolution provides more precise duty-cycle control.
- Lower resolution provides fewer duty-cycle steps.
- At extremely high frequencies, fine duty-cycle adjustment becomes impossible.

This project automatically adjusts the LEDC resolution according to the requested frequency.

The actual achievable frequency and resolution depend on the ESP32 clock configuration and LEDC hardware constraints.

---

## 🔬 Project Objectives

This project is not only about generating PWM signals.

It is also an experiment to understand:

1. ESP32 hardware PWM capabilities.
2. High-frequency digital signal generation.
3. Duty-cycle and frequency relationships.
4. Hardware timer and peripheral limitations.
5. Wireless communication in embedded systems.
6. Browser-based hardware control.
7. Oscilloscope-based signal analysis.

---

## 🚧 Future Improvements

This is the first experimental version. Several improvements are planned.

- [ ] Automatic frequency sweep.
- [ ] Actual output frequency measurement.
- [ ] Frequency measurement feedback through another GPIO.
- [ ] Advanced PWM resolution control.
- [ ] Multiple simultaneous PWM channels.
- [ ] Square-wave generation using alternative hardware peripherals.
- [ ] Experimental maximum-frequency testing.
- [ ] Frequency measurement and logging.
- [ ] Improved real-time dashboard.
- [ ] Waveform generation experiments using ESP32 SPI and I2S peripherals.

---

## ⚠️ Limitations

- This project currently generates PWM/square-wave signals, not arbitrary analog waveforms.
- The configured 40 MHz limit is not a guaranteed output capability.
- Actual frequency must be verified using suitable measurement equipment.
- Duty-cycle resolution decreases as frequency increases.
- High-frequency measurements are affected by oscilloscope bandwidth, probe characteristics, wiring, and signal integrity.
- The firmware currently uses one active LEDC output channel.

---

## 👨‍💻 Technologies Used

- ESP32-WROOM-32
- Arduino IDE
- Embedded C++
- ESP32 LEDC Peripheral
- Wi-Fi Access Point
- HTTP Web Server
- HTML5
- CSS3
- JavaScript
- DSO 510 Oscilloscope

---

## 👨‍🔬 Project Author

**Srijan Das**

Electronics & Communication Engineering Student
Academy of Technology

Interested in Embedded Systems, Electronics, IoT, Robotics, and Hardware Development.

---

## ⭐ Support & Contribution

If you find this project interesting, consider giving the repository a ⭐ Star!

Feel free to fork the project, experiment with the code, improve the dashboard, and explore the hardware limitations of the ESP32.

Let's experiment, measure, and build something interesting!

**Happy Experimenting! ⚡**
