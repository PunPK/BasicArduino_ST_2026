int swPin = 25;       // ขาที่ต่อสวิตช์
int count = 0;        // ตัวแปรเก็บจำนวนครั้งที่กด
float startTime = 0;  // ตัวแปรเก็บเวลาตอนเริ่มกดครั้งแรก

void setup() {
  Serial.begin(115200);
  pinMode(swPin, INPUT); // ตั้งค่าสวิตช์ (กด = LOW, ไม่กด = HIGH)
  Serial.println("====== Start Measure BPM Program ======");
  Serial.println("Press button 10 times to measure BPM...");
  Serial.println("---------------------------------------");
}

void loop() {
  if (digitalRead(swPin) == LOW) {      // เช็คว่าปุ่มถูกกดหรือไม่ (ค่าเป็น LOW)

    if (count == 0) {                   // ถ้าเป็นการกดครั้งแรก (count เป็น 0) ให้เริ่มจดบันทึกเวลา
      startTime = millis(); 
    }
    
    count = count + 1;
    Serial.print("Beat: ");
    Serial.println(count);
    
    delay(300);                         // หน่วงเวลา ป้องกันการกดค้างแล้วบอร์ดนับรัวๆ 
    
    if (count == 10) {                  // เมื่อกดครบ 10 ครั้ง ค่อยเอาเวลามาคำนวณ
      float stopTime = millis(); 
      float timeUsed_sec = (stopTime - startTime) / 1000.0; // แปลงเวลาที่ใช้เป็นวินาที
      
      // ---------------------------------------------------------
      // สิ่งที่ต้องทำ : เติมสมการคำนวณ BPM 
      // หลักการคิด: 
      //    ในเวลา timeUsed_sec วินาที หัวใจเต้น 10 ครั้ง
      //    ถ้าเวลา 60 วินาที (1 นาที) หัวใจจะเต้นกี่ครั้ง?
      
      float bpm = // เติมสมการตรงนี้
      
      // ---------------------------------------------------------
   
      Serial.print("Your BPM is: ");
      Serial.println(bpm);
      count = 0;            // รีเซ็ตตัวนับกลับเป็น 0 เพื่อรอการวัดรอบใหม่
      Serial.println("=======================================");
      Serial.println("\nReady for next measurement...");
    }
  }
}
