#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>
#include <functional>

const char* ssid = "Servo_Control";
const char* password = "12345678";

ESP8266WebServer server(80);
Servo myservo;

const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Servo Control Panel</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Courier New', monospace; }
  body { background: #0a0a0a; color: #fff; padding: 20px; text-align: center; }
  h1 { color: #fff; text-shadow: 0 0 10px #fff; margin-bottom: 20px; }
  .card { background: rgba(255,255,255,0.05); border: 1px solid rgba(255,255,255,0.3); border-radius: 10px; padding: 20px; margin: 10px auto; max-width: 400px; }
  .slider { width: 100%; margin: 20px 0; }
  .value { font-size: 24px; font-weight: bold; color: #fff; text-shadow: 0 0 10px #fff; }
  button { width: 100%; padding: 12px; background: transparent; border: 1px solid #fff; color: #fff; border-radius: 8px; cursor: pointer; margin-top: 10px; }
  button:hover { background: #fff; color: #000; }
  .btn-row { display: flex; gap: 10px; }
  .btn-row button { flex: 1; }
</style>
</head>
<body>
  <h1>🔧 Servo Control</h1>
  <div class="card">
    <div class="value" id="angleValue">90°</div>
    <input type="range" id="angleSlider" class="slider" min="0" max="180" value="90" oninput="updateValue()">
    <div class="btn-row">
      <button onclick="setAngle(0)">0°</button>
      <button onclick="setAngle(90)">90°</button>
      <button onclick="setAngle(180)">180°</button>
    </div>
    <button onclick="sendAngle()">SET ANGLE</button>
  </div>
  <script>
    function updateValue() {
      var slider = document.getElementById('angleSlider');
      document.getElementById('angleValue').innerText = slider.value + '°';
    }
    function setAngle(angle) {
      document.getElementById('angleSlider').value = angle;
      updateValue();
      sendAngle();
    }
    function sendAngle() {
      var angle = document.getElementById('angleSlider').value;
      fetch('/set?angle=' + angle)
        .then(function(res) { return res.text(); })
        .then(function(data) {
          document.getElementById('angleValue').innerText = data + '°';
        });
    }
  </script>
</body>
</html>
)rawliteral";

std::function<void()> handleRoot = []() {
    server.send(200, "text/html", htmlPage);
};

std::function<void()> handleSet = []() {
    if (server.hasArg("angle")) {
        int angle = server.arg("angle").toInt();
        if (angle < 0) angle = 0;
        if (angle > 180) angle = 180;
        myservo.write(angle);
        server.send(200, "text/plain", String(angle));
    } else {
        server.send(400, "text/plain", "No angle");
    }
};

std::function<void()> handleNotFound = []() {
    server.send(200, "text/html", htmlPage);
};

void setup() {
    Serial.begin(115200);
    delay(500);

    myservo.attach(D4);
    myservo.write(90);

    WiFi.softAP(ssid, password);
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", handleRoot);
    server.on("/set", handleSet);
    server.onNotFound(handleNotFound);
    server.begin();

    Serial.println("Servo Control Panel ready!");
}

void loop() {
    server.handleClient();
}
