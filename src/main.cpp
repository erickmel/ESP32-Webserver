#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>

#define NUM_LEDS 1
#define LED_PIN 8

//WiFi AP Credentials
const char* ssid = "Erick's Redmi Note 13"; 
const char* password = "aaaa1234";

WebServer server(80);

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void handleRoot() {
  String html = "<html><body>"
                "<h2>ESP32 LED Control</h2>"
                "<form action=\"/led\" method=\"POST\">"
                "<button name=\"state\" value=\"on\">Turn ON</button>"
                "<button name=\"state\" value=\"off\">Turn OFF</button>"
                "</form>"
                "</body></html>";
  server.send(200, "text/html", html);
}

void handleLed() {
  String state = server.arg("state");
  if (state == "on") {
    //digitalWrite(ledPin, HIGH);
    strip.setPixelColor(0, strip.Color(0, 0, 255));
    strip.show();
    delay(500);
    server.send(200, "text/html", "LED is ON<br><a href='/'>Back</a>");
  } else if (state == "off") {
    //digitalWrite(ledPin, LOW);
      // Off
    strip.setPixelColor(0, strip.Color(0, 0, 0));
    strip.show();
    delay(500);
    server.send(200, "text/html", "LED is OFF<br><a href='/'>Back</a>");
  } else {
    server.send(400, "text/html", "Invalid state");
  }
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

  server.on("/", handleRoot);
  server.on("/led", handleLed);
  server.begin();
}

void loop() {
  server.handleClient();
}