#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "esp";
const char* password = "12345678";

ESP8266WebServer server(80);

String data = "0,0,0";
float I1 = 0, I2 = 0, diff = 0;

void setup() {
  Serial.begin(9600);   // MUST match Arduino Serial.begin(9600)

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  // Read data from Arduino
  if (Serial.available()) {
     String data = Serial.readStringUntil('\n');
    sscanf(data.c_str(), "%f,%f,%f", &I1, &I2, &diff);
  }
}

void handleRoot() {

  String status;

  if (diff > 0.2) {
    status = "THEFT DETECTED";
  } else {
    status = "NORMAL";
  }

  String html =
  "<html><head><meta http-equiv='refresh' content='1'></head>"
  "<body style='font-size:20px;font-family:Arial;'>"
  "<h2>Energy Theft Detection</h2>"
  "<p>I1: " + String(I1) + "</p>"
  "<p>I2: " + String(I2) + "</p>"
  "<p>Diff: " + String(diff) + "</p>"
  "<h3>Status: " + status + "</h3>"
  "</body></html>";

  server.send(200, "text/html", html);
}