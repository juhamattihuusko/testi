#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

// --- WiFi credentials ---
const char* SSID     = "YOUR_WIFI_SSID";
const char* PASSWORD = "YOUR_WIFI_PASSWORD";

// Built-in LED pin (GPIO 2 on most ESP32 dev boards)
const int LED_PIN = 2;

AsyncWebServer server(80);

// Inline HTML page served at "/"
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Web Server</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; background: #1a1a2e; color: #eee; padding: 40px; }
    h1   { color: #e94560; }
    .btn { display: inline-block; margin: 10px; padding: 14px 28px;
           font-size: 18px; border: none; border-radius: 8px; cursor: pointer; }
    .on  { background: #0f3460; color: #fff; }
    .off { background: #16213e; color: #aaa; }
    #status { margin-top: 20px; font-size: 16px; color: #a8a8b3; }
  </style>
</head>
<body>
  <h1>ESP32 Web Server</h1>
  <p>Control the built-in LED</p>
  <button class="btn on"  onclick="send('/led/on')">LED ON</button>
  <button class="btn off" onclick="send('/led/off')">LED OFF</button>
  <p id="status">Ready</p>
  <script>
    async function send(path) {
      const res  = await fetch(path);
      const text = await res.text();
      document.getElementById('status').textContent = text;
    }
  </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  // Connect to WiFi
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Routes
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
    req->send_P(200, "text/html", INDEX_HTML);
  });

  server.on("/led/on", HTTP_GET, [](AsyncWebServerRequest* req) {
    digitalWrite(LED_PIN, HIGH);
    req->send(200, "text/plain", "LED is ON");
  });

  server.on("/led/off", HTTP_GET, [](AsyncWebServerRequest* req) {
    digitalWrite(LED_PIN, LOW);
    req->send(200, "text/plain", "LED is OFF");
  });

  // 404 handler
  server.onNotFound([](AsyncWebServerRequest* req) {
    req->send(404, "text/plain", "Not found");
  });

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Nothing needed — AsyncWebServer handles requests in the background
}
