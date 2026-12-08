🔥 Smart Smoke Detector
GPIO and Kernel-Model Concepts Using ESP32
<p align="center">
  <b>An Operating Systems mini project: simulated smoke detection with an ESP32, an MQ-2 gas sensor and Wokwi</b>
</p>

**📌 1. Project Overview**


The Smart Smoke Detector is a mini project for the Operating Systems (OS) course in Computer Science and Engineering (Academic Year 2026–27).
Smoke and combustible-gas incidents can develop quickly and need an early warning. The MQ-2 sensor's analog output changes with gas concentration. The ESP32 reads this output through an ADC-capable GPIO pin and compares it with a threshold to trigger automatic alerts.
The project is written in C++ (Arduino framework) with PlatformIO in VS Code and is simulated in Wokwi, so no physical hardware is required.
📝 Problem Statement
Design a simulated smoke-detection system that reads a gas sensor through GPIO, compares its reading with a threshold, and activates visual and audible alerts when the threshold is exceeded.

**🎯 Objectives**


Read the gas sensor's analog output.
Define a detection threshold.
Activate the red LED and buzzer when the threshold is exceeded.
Show the normal condition using the green LED.
Organize hardware access using GPIO functions.

**🔭 Scope**


Wokwi-based simulation.
ESP32 with an MQ-2 gas sensor.
LED and buzzer alerts.
C++ programming using PlatformIO.
Demonstration of GPIO and driver abstraction.
Educational model, not a certified fire or life-safety alarm.




✨ 2. Key Features
---

**Feature	Description**

Analog Sensor Reading	The sensor is read with `analogRead()` on ADC pin GPIO 34 every 500 ms.

Threshold Detection	Each reading is compared with `SMOKE_THRESHOLD` (2000). Smoke is detected when the reading is greater than the threshold.

Red LED Warning	The red LED turns ON when smoke is detected.

Audible Alarm	The buzzer sounds together with the red LED.

Normal Status	The green LED stays ON while the reading is at or below the threshold.

Serial Monitoring	Readings and status messages are printed at 115200 baud.

GPIO Driver Abstraction	Pin-level operations are wrapped in `gpio_driver.h`.




🛠️ 3. Hardware Components (Simulated in Wokwi)
---

**S.No.	Component	Wokwi Part	Purpose**

1	ESP32 DevKit C V4	`board-esp32-devkit-c-v4`	Reads the sensor and controls the outputs

2	Gas sensor (MQ-2)	`wokwi-gas-sensor`	Detects smoke and combustible gas

3	Red LED	`wokwi-led`	Smoke / alarm indicator

4	Green LED	`wokwi-led`	Normal-condition indicator

5	220 Ω resistor × 2	`wokwi-resistor`	Current limiting, one per LED

6	Buzzer	`wokwi-buzzer`	Audible alarm



🔌 4. Circuit Connections
---

Component	Pin	ESP32 Connection

Gas sensor	VCC	VIN

Gas sensor	GND	GND

Gas sensor	AOUT	GPIO 34 (analog input)

Red LED	Anode (A)	GPIO 25

Red LED	Cathode (C)	220 Ω resistor → GND

Green LED	Anode (A)	GPIO 26

Green LED	Cathode (C)	220 Ω resistor → GND

Buzzer	Pin 1	GPIO 27

Buzzer	Pin 2	GND

The initial simulated gas level in `diagram.json` is 400 ppm.




🧠 5. OS Background: GPIO, Drivers and the Kernel Model
---


GPIO (General Purpose Input/Output) pins let software read input signals and drive output devices.

The MQ-2 analog output is read through the ADC-capable input pin GPIO 34.

GPIO 25, 26 and 27 drive the red LED, green LED and buzzer.

`gpio_driver.h` hides pin-level operations behind functions such as `gpio_read_sensor()` and `gpio_alarm_on()`.

`main.cpp` calls these functions instead of touching pins directly, separating application logic from hardware control.

> ⚠️ **Driver Abstraction vs Kernel Module**  

> `gpio_driver.h` is a driver-style abstraction on the Arduino framework. A real kernel module runs inside the OS kernel; **this project does not implement or modify one.**



🏗️ 6. System Architecture
---

```text
 ┌─────────────┐    ┌──────────────┐    ┌──────────────┐    ┌──────────────────┐    ┌──────────────────┐    ┌────────────────────┐
 │ Gas Sensor  │ →  │  GPIO / ADC  │ →  │ GPIO Driver  │ →  │ Detection Logic  │ →  │ Alarm Control    │ →  │ LEDs and Buzzer    │
 │ MQ-2 analog │    │ Analog read  │    │ gpio_driver.h│    │ Threshold check  │    │ Alarm ON / OFF   │    │ GPIO 25, 26, 27    │
 └─────────────┘    │ on GPIO 34   │    └──────────────┘    └──────────────────┘    └──────────────────┘    └────────────────────┘
                    └──────────────┘
```

Data flows left to right: the sensor reading passes through the GPIO driver to the detection logic, which controls the alarm outputs. The Serial Monitor is an additional output for readings and status messages.




🧩 7. Implementation Modules
---

**Module	Responsibility**


Sensor Input	`gpio_read_sensor()` reads the analog MQ-2 value from GPIO 34 every 500 ms.

GPIO Driver	`gpio_init()` configures the pins; `gpio_alarm_on()` / `gpio_alarm_off()` control the LEDs and buzzer.

Threshold Check	`loop()` in `main.cpp` compares each reading with `SMOKE_THRESHOLD` (2000; ADC range 0–4095).

Alarm Controller	Smoke: red LED and buzzer ON, green LED OFF. Normal: green LED ON, red LED and buzzer OFF.

Serial Monitor	Displays sensor readings and system status at 115200 baud.




💻 8. Technology Stack
---

**Layer	Technology	Purpose**

Controller	ESP32 DevKit	Reads the sensor and controls outputs

Sensor	MQ-2 gas sensor	Detects smoke and combustible gas

Programming	C++ with Arduino framework	Main program and detection logic

GPIO Driver	`gpio_driver.h`	Hardware abstraction for GPIO operations

IDE	VS Code	Code editing

Build Tool	PlatformIO (`esp32dev` board, `espressif32` platform)	Compilation and ESP32 board setup

Simulation	Wokwi	Virtual circuit testing




📂 9. Project Structure
---

```text
Smoke-Detection-OS/
│
├── include/
│   └── gpio_driver.h
│
├── src/
│   └── main.cpp
│
├── diagram.json
├── platformio.ini
└── wokwi.toml
```

**File	Description**

`include/gpio_driver.h`	Pin definitions and GPIO driver functions: `gpio_init()`, `gpio_read_sensor()`, `gpio_alarm_on()`, `gpio_alarm_off()`.

`src/main.cpp`	Main application: reads the sensor, applies the threshold, controls the alarm and prints status messages.

`diagram.json`	Wokwi circuit: parts and wiring.

`platformio.ini`	PlatformIO configuration: `esp32dev` board, Arduino framework, serial monitor speed 115200.

`wokwi.toml`	Points Wokwi to the PlatformIO build output (`.pio/build/esp32dev/firmware.bin` and `firmware.elf`).




⚙️ 10. Working Principle
---

Initialization: `setup()` starts the Serial Monitor at 115200 baud, calls `gpio_init()` to configure the pins, and calls `gpio_alarm_off()` so the system starts 

in the normal condition (green LED ON). It then prints `Smoke Detection System Started`.

Sensor reading: In `loop()`, `gpio_read_sensor()` returns the analog value from GPIO 34 and it is printed as `Smoke Sensor Value: <reading>`.

Threshold comparison: The reading is compared with `SMOKE_THRESHOLD` (2000).

Smoke condition (reading > 2000): The program prints `WARNING! SMOKE DETECTED!` and calls `gpio_alarm_on()` (red LED ON, green LED OFF, buzzer ON).

Normal condition (reading ≤ 2000): The program prints `Air is Normal` and calls `gpio_alarm_off()` (red LED OFF, green LED ON, buzzer OFF).

Repeat: The loop waits 500 ms and repeats, so the alarm turns OFF automatically when the gas level drops.

**🔄 Program Flow**
```text
        START
          |
     Serial.begin(115200)
          |
      gpio_init()
          |
     gpio_alarm_off()
          |
  "Smoke Detection System Started"
          |
          v
 ┌──> Read sensor (GPIO 34)
 │        |
 │   Print sensor value
 │        |
 │   value > 2000 ?
 │     /        \\
 │   YES         NO
 │    |           |
 │ "WARNING!   "Air is Normal"
 │  SMOKE         |
 │  DETECTED!"  gpio_alarm_off()
 │    |        (green ON, red/buzzer OFF)
 │ gpio_alarm_on()   |
 │ (red + buzzer ON) |
 │    \             /
 │     delay(500 ms)
 └─────────┘
```
---



📄 11. Source Code Summary
---

`include/gpio_driver.h`
```cpp
#define SMOKE_SENSOR 34
#define RED_LED 25
#define GREEN_LED 26
#define BUZZER 27
```

**Function	Behaviour**

`gpio_init()`	Sets GPIO 34 as input and GPIO 25, 26, 27 as outputs.

`gpio_read_sensor()`	Returns `analogRead(SMOKE_SENSOR)`.

`gpio_alarm_on()`	Red LED HIGH, green LED LOW, buzzer HIGH.

`gpio_alarm_off()`	Red LED LOW, green LED HIGH, buzzer LOW.

`src/main.cpp`

```cpp

#define SMOKE_THRESHOLD 2000
```

`setup()` initializes the serial port and GPIO. `loop()` reads the sensor, prints the value, compares it with the threshold, switches the alarm state and waits 500 ms.




🧪 12. Testing and Expected Observations
---

Test Case	Procedure	Expected Result
Normal reading	Keep the simulated gas level low (below threshold)	Green LED ON; red LED and buzzer OFF; `Air is Normal` printed
Threshold crossing	Raise the gas concentration above the threshold	Red LED and buzzer ON; `WARNING! SMOKE DETECTED!` printed
Recovery	Lower the gas concentration below the threshold	Alarm turns OFF; green LED ON
GPIO output	Observe GPIO 25, 26 and 27 in both conditions	Outputs switch with the alarm state
Serial output	Open the Serial Monitor at 115200 baud	Sensor values and status messages appear every 500 ms
> **Note:** These are expected results from the program logic. They are to be confirmed by running the Wokwi simulation, and the threshold (2000) is to be tuned using the observed sensor readings.




🚀 13. How to Run the Project
---

**Clone the repository:**
```bash
   git clone https://github.com/vishnu12234/Smoke-Detection-OS.git
   ```

Open the project folder in VS Code with the PlatformIO extension installed.

Build the project (PlatformIO: Build). This creates `firmware.bin` and `firmware.elf` in `.pio/build/esp32dev/`, which `wokwi.toml` uses.

Start the Wokwi simulation (the circuit is defined in `diagram.json`).

Open the Serial Monitor at 115200 baud.

Change the gas level on the simulated gas sensor and observe the LEDs, buzzer and serial messages.




🔮 14. Future Scope (Proposed)
----


Add an OLED/LCD display.

Add FreeRTOS multitasking.

Demonstrate GPIO interrupts.

Add Wi-Fi notifications.

Test with calibrated physical hardware (MQ-2 output voltage-divided for the ESP32 ADC).




📚 15. Concepts Learned
---

GPIO configuration and digital input/output.

Analog sensing through the ESP32 ADC.

Threshold-based detection logic.

Driver-style hardware abstraction, and how it differs from a real kernel module.

Separation of application logic from hardware control.

Embedded C++ development with PlatformIO and simulation with Wokwi.




🏁 16. Conclusion
---

The ESP32 reads sensor data through GPIO/ADC, and threshold logic activates the visual and audible alert. GPIO abstraction separates hardware operations from application logic, and Wokwi supports virtual testing.

The project is a driver-style abstraction on the Arduino framework, not a real OS kernel module, and it is an educational model rather than a certified life-safety device.




👥 17. Team
---

**Name	           USN**

Vishnu S Sharma -	26UG1BYCS471-T

Kunal Kundan Mhalunge -	26UG1BYCS473-T

Chidananda D S - 26UG1BYCS489-T

Operating Systems (OS) mini project, Computer Science and Engineering, Academic Year 2026–27.
---
<p align="center">
  <b>🔥 Smart Smoke Detector</b><br>
  Built using ESP32, MQ-2, C++, PlatformIO and Wokwi.
</p>
