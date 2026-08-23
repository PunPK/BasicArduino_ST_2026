#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// ตั้งค่า Wi-Fi
const char* ssid = "YOUR_WIFI";         // ชื่อ WiFi    เปลี่ยน 
const char* password = "YOUR_PASSWORD"; // รหัสผ่าน WiFi เปลี่ยน 

// ตั้งค่า Google Apps Script 
String GOOGLE_SCRIPT_ID = "AKfycbxVCByFAL4lWZGE..."; // เปลี่ยน 

int dhtPin = 25;
int alarm_pin = 27;

DHT dht(dhtPin, DHT22);

void sendToGoogleSheets(float temp, float humi, String status) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    
    // ประกอบ URL ส่งค่าผ่าน GET
    String url = "https://script.google.com/macros/s/" + GOOGLE_SCRIPT_ID + "/exec?";
    url += "temp=" + String(temp, 1);
    url += "&humi=" + String(humi, 1);
    url += "&status=" + status;

    http.begin(url.c_str());
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.print("Uploaded to Google Sheets: ");
      Serial.println(http.getString());
    } else {
      Serial.print("Upload Error Code: ");
      Serial.println(httpCode);
    }
    http.end();
  } else {
    Serial.println("WiFi Disconnected!");
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  pinMode(alarm_pin, OUTPUT);
  digitalWrite(alarm_pin, HIGH);

  Serial.println("=== Mushroom Farm Monitor ===");
  Serial.println("Condition: Temp <= 30 *C and Humidity >= 80 %");
  Serial.println("---------------------------------------------");

  // เชื่อมต่อ WiFi
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.println("---------------------------------------------");
}

void loop() {
  delay(2000);

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Temp: ");
  Serial.print(t);
  Serial.print(" *C | Hum: ");
  Serial.print(h);
  Serial.println(" %");

  String currentStatus = "Normal";

  if (t > 35.0 || h < 80.0) {
    Serial.println("WARNING: Turn ON Water Pump!");
    digitalWrite(alarm_pin, LOW);
    currentStatus = "WARNING";
  } else {
    Serial.println("Status: Normal");
    digitalWrite(alarm_pin, HIGH);
    currentStatus = "Normal";
  }

  // ส่งข้อมูลขึ้น Google Sheets
  Serial.println("\n--- ส่งข้อมูลขึ้น Google Sheets ---");
  Serial.printf("Temp: %.1f °C, Humi: %.1f %%, Status: %s\n", t, h, currentStatus);
  sendToGoogleSheets(t, h, currentStatus);

  Serial.println("=============================================");
}