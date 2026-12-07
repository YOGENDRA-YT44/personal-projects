#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Hotspot Credentials
const char* ssid = "YOGENDRA_YT";
const char* password = "44444444";

// L298N Motor Pins
const int ENA = 14;
const int IN1 = 27;
const int IN2 = 26;
const int IN3 = 25;
const int IN4 = 33;
const int ENB = 32;

int motorSpeed = 200; // Range: 0 to 255

WebServer server(80);

// HTML Controller Interface
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1, user-scalable=no">
  <title>ESP32 Wi-Fi Car</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; background: #121212; color: white; margin-top: 40px; }
    .grid { display: grid; grid-template-columns: repeat(3, 95px); gap: 15px; justify-content: center; margin-top: 30px; }
    button { height: 85px; font-size: 22px; border-radius: 14px; border: none; background: #2979ff; color: white; user-select: none; touch-action: manipulation; }
    button:active { background: #1565c0; }
    .stop { background: #d32f2f; }
  </style>
</head>
<body>
  <h2>ESP32 Wi-Fi Car</h2>
  <div class="grid">
    <div></div>
    <button ontouchstart="send('F')" ontouchend="send('S')" onmousedown="send('F')" onmouseup="send('S')">FWD</button>
    <div></div>
    <button ontouchstart="send('L')" ontouchend="send('S')" onmousedown="send('L')" onmouseup="send('S')">LEFT</button>
    <button class="stop" onclick="send('S')">STOP</button>
    <button ontouchstart="send('R')" ontouchend="send('S')" onmousedown="send('R')" onmouseup="send('S')">RIGHT</button>
    <div></div>
    <button ontouchstart="send('B')" ontouchend="send('S')" onmousedown="send('B')" onmouseup="send('S')">REV</button>
    <div></div>
  </div>
  <script>
    function send(dir) { fetch('/move?dir=' + dir); }
  </script>
</body>
</html>
)rawliteral";

void setMotors(int in1, int in2, int in3, int in4, int spd) {
  digitalWrite(IN1, in1);
  digitalWrite(IN2, in2);
  digitalWrite(IN3, in3);
  digitalWrite(IN4, in4);
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
}

void handleRoot() {
  server.send(200, "text/html", index_html);
}

void handleMove() {
  String dir = server.arg("dir");
  if (dir == "F") setMotors(HIGH, LOW, HIGH, LOW, motorSpeed);
  else if (dir == "B") setMotors(LOW, HIGH, LOW, HIGH, motorSpeed);
  else if (dir == "L") setMotors(LOW, HIGH, HIGH, LOW, motorSpeed);
  else if (dir == "R") setMotors(HIGH, LOW, LOW, HIGH, motorSpeed);
  else setMotors(LOW, LOW, LOW, LOW, 0);
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  setMotors(LOW, LOW, LOW, LOW, 0);

  WiFi.softAP(ssid, password);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/move", handleMove);
  server.begin();
}

void loop() {
  server.handleClient();
}
