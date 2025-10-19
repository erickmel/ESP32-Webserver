#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>
#include <LittleFS.h>

#define NUM_LEDS 1
#define LED_PIN 8

//WiFi AP Credentials
const char* ssid = "Erick's Redmi Note 13"; 
const char* password = "aaaa1234";

bool ledState = false;

WebServer server(80);

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void handleLed() {
  String state = server.arg("state");
  if (state == "on") {
    strip.setPixelColor(0, strip.Color(0, 0, 255));
    strip.show();
    delay(500);
    ledState = true;
  } else if (state == "off") {
    strip.setPixelColor(0, strip.Color(0, 0, 0));
    strip.show();
    delay(500);
    ledState = false;
  }
  server.send(200, "text/plain", ledState ? "ON" : "OFF");
}

void handleStatus() {
  server.send(200, "text/plain", ledState ? "ON" : "OFF");
}

void handleRoot() {
  File file = LittleFS.open("/index.html", "r");
  if (!file) {
    server.send(500, "text/plain", "File not found");
    return;
  }
  server.streamFile(file, "text/html");
  file.close();
}

void setup() {
  
  strip.begin();
  strip.show(); // Initialize all pixels to "off"
  
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());

  if (!LittleFS.begin(false)) {
  Serial.println("Mount failed!");
  return;
  }
  server.on("/", handleRoot);
  server.on("/led", handleLed);
  server.on("/status", handleStatus);
  server.begin();
}

void loop() {
  server.handleClient();
}