#include "DHT.h"

int dhtPin = 25;
int alarm_pin  = 27;          
DHT dht(dhtPin, DHT22);

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("=== Mushroom Farm Monitor ===");
  Serial.println("Condition: Temp <= 30 *C and Humidity >= 80 %");
  Serial.println("---------------------------------------------");
  pinMode(alarm_pin,OUTPUT);
  digitalWrite(alarm_pin, HIGH);
}

void loop() {
  delay(2000);

  float h = dht.readHumidity();     // อ่านความชื้น
  float t = dht.readTemperature();  // อ่านอุณหภูมิ

  Serial.print("Temp: ");
  Serial.print(t);
  Serial.print(" *C | Hum: ");
  Serial.print(h);
  Serial.println(" %");

  if (t > 30.0 || h < 80.0) {
    // ถ้าอุณหภูมิมากกว่า 30 หรือ ความชื้นน้อยกว่า 80
    Serial.println("WARNING: Turn ON Water Pump!");
    digitalWrite(alarm_pin, LOW);
  } else {
    // ถ้าไม่เข้าเงื่อนไขด้านบนเลย แสดงว่าอากาศปกติ
    Serial.println("Status: Normal");
    digitalWrite(alarm_pin, HIGH);
  }
  
  Serial.println("=============================================");
}