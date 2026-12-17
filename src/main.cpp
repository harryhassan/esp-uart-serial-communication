#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Hardware Pin Definition
const int LED_PIN = 18; // GPIO 18

// Access Point (Hotspot) Credentials
const char *ssid = "ESP32-LED-Control";
const char *password = "12345678"; // Minimum 8 characters

WebServer server(80);

// Current LED state tracker
bool ledState = false;

// Function to generate the HTML web interface
String getHTML() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<style>";
  html += "body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #f4f4f9; }";
  html += "h1 { color: #333; }";
  html += ".btn { display: inline-block; padding: 15px 35px; font-size: 20px; text-decoration: none; border-radius: 8px; color: white; cursor: pointer; transition: 0.2s; }";
  html += ".on { background-color: #28a745; }";
  html += ".off { background-color: #dc3545; }";
  html += ".status { font-size: 18px; margin: 20px; font-weight: bold; }";
  html += "</style></head><body>";
  
  html += "<h1>ESP32 Hotspot LED Control</h1>";
  html += "<p class=\"status\">LED Status: " + String(ledState ? "<span style='color:green;'>ON</span>" : "<span style='color:red;'>OFF</span>") + "</p>";
  
  if (ledState) {
    html += "<a href=\"/toggle\" class=\"btn off\">Turn OFF</a>";
  } else {
    html += "<a href=\"/toggle\" class=\"btn on\">Turn ON</a>";
  }

  html += "</body></html>";
  return html;
}

// Handler for root path ("/")
void handleRoot() {
  server.send(200, "text/html", getHTML());
}

// Handler for toggle action ("/toggle")
void handleToggle() {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  
  // Redirect back to main page to update state
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // Start with LED turned off

  // Start ESP32 in Access Point mode
  Serial.println("\nConfiguring Access Point...");
  WiFi.softAP(ssid, password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  // Define HTTP route handlers
  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);

  // Start the web server
  server.begin();
  Serial.println("HTTP server started.");
}

void loop() {
  server.handleClient();
}