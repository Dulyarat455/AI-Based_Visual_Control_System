#include <WiFi.h>
#include <WebServer.h>

// กำหนดข้อมูล WiFi (เปลี่ยนให้ตรงกับของคุณ)
const char* ssid     = "wifi_name";
const char* password = "your_password";

// กำหนดพิน LED เป็น GPIO22
const int LED_PIN = 22;

// สร้าง WebServer บนพอร์ต 80
WebServer server(80);

// ฟังก์ชันจัดการ /on
void handleOn() {
  digitalWrite(LED_PIN, HIGH);
  server.send(200, "text/plain", "GPIO22 is HIGH");
}

// ฟังก์ชันจัดการ /off
void handleOff() {
  digitalWrite(LED_PIN, LOW);
  server.send(200, "text/plain", "GPIO22 is LOW");
}

// ฟังก์ชันจัดการ 404 (หา route ไม่เจอ)
void handleNotFound(){
  server.send(404, "text/plain", "Not Found");
}

void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.printf("Connecting to %s …\n", ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/on",  HTTP_GET, handleOn);
  server.on("/off", HTTP_GET, handleOff);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
