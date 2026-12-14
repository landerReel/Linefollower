// Proof of Concept: WiFi Access Point & Webserver op Arduino Nano ESP32
#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "Lijnvolger-Robot";
const char* AP_PASS = "12345678";

const uint8_t PIN_LED = D10;
WebServer server(80);
bool ledState = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  // Start lokaal WiFi Access Point op standaard IP 192.168.4.1
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("Access Point actief. IP-adres: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    String html = "<!DOCTYPE html><html lang='nl'><head><meta charset='UTF-8'>"
                  "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
                  "<title>WiFi Test</title></head><body style='font-family:sans-serif;text-align:center;padding:30px;'>"
                  "<h2>WiFi Verbinding OK</h2>"
                  "<p>Status-LED op D10: <b>" + String(ledState ? "AAN" : "UIT") + "</b></p>"
                  "<p><a href='/toggle' style='padding:14px 24px;background:#22c55e;color:#000;text-decoration:none;border-radius:8px;font-weight:bold;'>Schakel LED</a></p>"
                  "</body></html>";
    server.send(200, "text/html", html);
  });

  server.on("/toggle", []() {
    ledState = !ledState;
    digitalWrite(PIN_LED, ledState ? HIGH : LOW);
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}