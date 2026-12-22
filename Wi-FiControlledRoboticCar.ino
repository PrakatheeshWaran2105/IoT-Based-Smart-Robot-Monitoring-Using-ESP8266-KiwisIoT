
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <KiwisIoT.h>

// =====================================
// WIFI CONFIGURATION
// =====================================
const char* ssid = "wifiname";
const char* password = "wifipassword";

// KiwisIoT Dashboard ID
const char* topic = "dash_ID";

// KiwisIoT Initialization
KiwisIoT kiwis(ssid, password, topic);

// Web Server
ESP8266WebServer server(80);

// =====================================
// L298N MOTOR CONNECTIONS
// =====================================
#define IN1 D1
#define IN2 D2
#define IN3 D5
#define IN4 D6

// =====================================
// ROBOT VARIABLES
// =====================================
String robotStatus = "Stopped";

// Start enabled so direction buttons work immediately.
// Power OFF from dashboard disables movement.
bool powerState = true;

unsigned long lastStatusSend = 0;

// =====================================
// STOP ROBOT
// =====================================
void stopRobot() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  robotStatus = "Stopped";

  Serial.println("Robot Stopped");
}

// =====================================
// FORWARD
// =====================================
void forward() {

  if (!powerState) {
    Serial.println("Power OFF - Movement Disabled");
    return;
  }

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  robotStatus = "Forward";

  Serial.println("Moving Forward");
}

// =====================================
// BACKWARD
// =====================================
void backward() {

  if (!powerState) {
    Serial.println("Power OFF - Movement Disabled");
    return;
  }

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  robotStatus = "Backward";

  Serial.println("Moving Backward");
}

// =====================================
// LEFT
// =====================================
void turnLeft() {

  if (!powerState) return;

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  robotStatus = "Left";

  Serial.println("Turning Left");
}

// =====================================
// RIGHT
// =====================================
void turnRight() {

  if (!powerState) return;

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  robotStatus = "Right";

  Serial.println("Turning Right");
}

// =====================================
// POWER ON
// =====================================
void powerOn() {

  powerState = true;

  robotStatus = "Ready";

  Serial.println("Robot Power ON");
}

// =====================================
// POWER OFF
// =====================================
void powerOff() {

  powerState = false;

  stopRobot();

  robotStatus = "Power OFF";

  Serial.println("Robot Power OFF");
}

// =====================================
// SEND STATUS TO KIWISIOT
// =====================================
void updateDashboard() {

  kiwis.send("5", robotStatus.c_str());

  Serial.print("[TX] Robot Status: ");
  Serial.println(robotStatus);
}

// =====================================
// KIWISIOT RECEIVE CALLBACK
// =====================================
void onControl(String channel, String value) {

  Serial.print("[RX] CH=");
  Serial.print(channel);

  Serial.print(" VAL=");
  Serial.println(value);

  // Remove source metadata
  int commaIndex = value.indexOf(',');

  if (commaIndex >= 0) {
    value = value.substring(0, commaIndex);
  }

  value.trim();
  value.toLowerCase();

  Serial.print("Processed Command: ");
  Serial.println(value);

  // =================================
  // CHANNEL 0 - MOVEMENT
  // =================================
  if (channel == "0") {

    if (value == "forward" || value == "f") {

      forward();

    }
    else if (value == "back" ||
             value == "backward" ||
             value == "b") {

      backward();

    }
    else if (value == "left" || value == "l") {

      turnLeft();

    }
    else if (value == "right" || value == "r") {

      turnRight();

    }
    else if (value == "stop" || value == "s") {

      stopRobot();

    }
    else {

      Serial.println("Unknown Movement Command");
      return;
    }
  }

  // =================================
  // CHANNEL 1 - POWER
  // =================================
  else if (channel == "1") {

    if (value == "on" || value == "1") {

      powerOn();

    }
    else if (value == "off" || value == "0") {

      powerOff();

    }
  }

  else {

    Serial.println("Unknown Channel");
    return;
  }

  updateDashboard();
}

// =====================================
// WEB CONTROL PAGE
// =====================================
void handleRoot() {

  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>WiFi Robot Controller</title>

<style>

body {
  font-family: Arial;
  text-align: center;
  background: #eef3f8;
}

h2 {
  color: #1565c0;
}

button {
  width: 105px;
  height: 60px;
  margin: 7px;
  border: none;
  border-radius: 12px;
  background: #1976d2;
  color: white;
  font-size: 15px;
  font-weight: bold;
}

.stop {
  background: #e53935;
}

</style>

</head>

<body>

<h2>Wi-Fi Controlled Robot</h2>

<button onclick="move('forward')">
FORWARD
</button>

<br>

<button onclick="move('left')">
LEFT
</button>

<button class="stop" onclick="move('stop')">
STOP
</button>

<button onclick="move('right')">
RIGHT
</button>

<br>

<button onclick="move('back')">
BACKWARD
</button>

<br><br>

<button onclick="move('on')">
POWER ON
</button>

<button class="stop" onclick="move('off')">
POWER OFF
</button>

<script>

function move(command) {

  fetch('/move?cmd=' + command)
  .then(response => response.text())
  .then(data => console.log(data));

}

</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

// =====================================
// WEB COMMAND HANDLER
// =====================================
void handleMove() {

  if (!server.hasArg("cmd")) {

    server.send(400, "text/plain", "Missing Command");

    return;
  }

  String command = server.arg("cmd");

  command.toLowerCase();

  if (command == "forward") {
    forward();
  }

  else if (command == "back") {
    backward();
  }

  else if (command == "left") {
    turnLeft();
  }

  else if (command == "right") {
    turnRight();
  }

  else if (command == "stop") {
    stopRobot();
  }

  else if (command == "on") {
    powerOn();
  }

  else if (command == "off") {
    powerOff();
  }

  updateDashboard();

  server.send(200, "text/plain", robotStatus);
}

// =====================================
// SETUP
// =====================================
void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("SMART ROBOT CAR STARTING");

  // Motor pin configuration
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopRobot();

  // Initialize KiwisIoT
  Serial.println("Initializing KiwisIoT...");

  kiwis.begin();

  // Register receiving callback
  kiwis.onReceive(onControl);

  Serial.println("KiwisIoT Initialized");

  // Start web server
  server.on("/", handleRoot);

  server.on("/move", handleMove);

  server.begin();

  Serial.println("Web Server Started");
}

// =====================================
// MAIN LOOP
// =====================================
void loop() {

  // Maintain KiwisIoT connection
  kiwis.run();

  // Handle browser control
  server.handleClient();

  // Publish status every 3 seconds
  if (millis() - lastStatusSend >= 3000) {

    lastStatusSend = millis();

    updateDashboard();
  }
}
