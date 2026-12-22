# IoT-Based Smart Robot Monitoring Using ESP8266 and KiwisIoT

## Project Overview

The IoT-Based Smart Robot Monitoring System is a Wi-Fi-controlled robotic car developed using NodeMCU ESP8266 and the KiwisIoT platform.

The system allows users to remotely control the robotic car using a Wi-Fi connection and monitor its movement status through the KiwisIoT dashboard.

The L298N motor driver controls two DC geared motors based on commands received from the IoT platform.

## Features

- Wi-Fi-based robotic car control
- Remote Forward and Backward movement
- Left and Right turning control
- Stop functionality
- Power ON/OFF control
- Real-time robot movement status
- KiwisIoT cloud communication
- Local web browser control

## Hardware Requirements

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| L298N Motor Driver | 1 |
| DC Geared Motors | 2 |
| Robot Car Chassis | 1 |
| Wheels | 2 |
| Caster Wheel | 1 |
| Battery Pack | 1 |
| Jumper Wires | 1 Set |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Arduino Library
- KiwisIoT Account

## Pin Configuration

### NodeMCU ESP8266 to L298N

| ESP8266 Pin | L298N Pin |
|---|---|
| D1 | IN1 |
| D2 | IN2 |
| D5 | IN3 |
| D6 | IN4 |
| GND | GND |

### Motor Connections

| L298N Output | Motor |
|---|---|
| OUT1, OUT2 | Left Motor |
| OUT3, OUT4 | Right Motor |

Keep ENA and ENB jumpers installed for basic motor control.

## Working Principle

1. NodeMCU ESP8266 connects to the configured Wi-Fi network.
2. KiwisIoT establishes cloud communication using MQTT.
3. The user sends movement commands from the dashboard.
4. ESP8266 receives and processes the commands.
5. L298N controls the DC motors.
6. The robotic car moves according to the selected direction.
7. Robot movement status is transmitted to the KiwisIoT dashboard.

## Robot Movement Commands

| Command | Function |
|---|---|
| Forward | Move forward |
| Back | Move backward |
| Left | Turn left |
| Right | Turn right |
| Stop | Stop both motors |

## KiwisIoT Dashboard Configuration

The project uses the following proposed channel mapping:

| Channel | Description |
|---|---|
| 0 | Incoming movement commands |
| 1 | Power control |
| 5 | Outgoing robot movement status |

Example status values:

- Forward
- Backward
- Left
- Right
- Stopped
- Power OFF

The dashboard's custom controller must use matching channel IDs and command values.

## Arduino Code

The project firmware is developed using Arduino C++.

Main libraries:

```cpp
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <KiwisIoT.h>
```

KiwisIoT communication:

```cpp
kiwis.begin();

kiwis.run();

kiwis.send("5", robotStatus.c_str());
```

The firmware also supports incoming dashboard commands through the KiwisIoT receive callback.

## Installation and Setup

### Step 1: Install Arduino IDE

Download Arduino IDE:

https://www.arduino.cc/en/software/

### Step 2: Install ESP8266 Board Package

Add the ESP8266 board package and select:

NodeMCU 1.0 (ESP-12E Module).

### Step 3: Install KiwisIoT Library

GitHub repository:

https://github.com/Kiwistron/KiwisIoT

Download the library ZIP and install it through:

Arduino IDE → Sketch → Include Library → Add .ZIP Library.

### Step 4: Configure Wi-Fi and Dashboard

Update the following values in the Arduino program:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* topic = "YOUR_DASHBOARD_TOPIC_ID";
```

Never upload your actual Wi-Fi password or private credentials to a public repository.

### Step 5: Upload the Program

1. Connect NodeMCU ESP8266 to your computer.
2. Select the correct board.
3. Select the correct COM port.
4. Upload the program.
5. Open Serial Monitor at 115200 baud.

### Step 6: Control the Robot

Open the KiwisIoT dashboard and use the direction buttons to control the robotic car.

You can also use the local web control interface by opening the ESP8266 IP address in a browser connected to the same Wi-Fi network.

## Applications

- Educational robotics
- IoT-based vehicle control
- Wireless robotic systems
- Remote robotics experiments
- Smart automation demonstrations

## Future Enhancements

- Ultrasonic obstacle detection
- Battery voltage monitoring
- Motor speed monitoring
- Temperature monitoring
- Autonomous navigation
- Live video streaming

## Conclusion

This project demonstrates the integration of robotics and IoT technology using NodeMCU ESP8266 and KiwisIoT.

It provides wireless robotic car control and real-time movement status monitoring through an IoT dashboard. The system can be extended with additional sensors and automation features for more advanced robotic applications.

PRoject Link:https://www.hackster.io/prakatheesh2105/iot-based-smart-robot-monitoring-using-esp8266-kiwisiot-5ecf83

- KiwisIoT Platform: https://kiwisiot.in/
- KiwisIoT Arduino Library: https://github.com/Kiwistron/KiwisIoT

