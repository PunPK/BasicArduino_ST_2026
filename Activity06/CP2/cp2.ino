int led1 = 12;
int led2 = 13;
int led3 = 14;
int swStart = 25;

void setup() {
  Serial.begin(115200);
  pinMode(led1, OUTPUT); 
  pinMode(led2, OUTPUT); 
  pinMode(led3, OUTPUT);
  pinMode(swStart, INPUT);
  Serial.println("=== F1 REACTION TEST ===");
}

void loop() {
  
  // 1.ตั้งค่าให้ดับทุกดวง
  digitalWrite(led1, ...);
  digitalWrite(led2, ...);
  digitalWrite(led3, ...);
  Serial.println("\nGet ready...");
  delay(1000); 
  
  // 2.ตั้งค่าให้ LED ดวงแรกติด
  Serial.println("1...");
  digitalWrite(led1, ...);
  delay(2000);

  // 3.ตั้งค่าให้ LED ดวงแรก และดวงที่สองติด
  Serial.println("2...");
  digitalWrite(led2, ...);
  delay(2000);

  delay(random(1000, 3000));      // สุ่มเวลารอก่อนไฟดวงที่ 3
  Serial.println("GO!!!");
  // 4.ตั้งค่าให้ LED ทุกดวงติด
  digitalWrite(led3, ...);

  float startTime = millis();

  while(digitalRead(swStart) == ...);    // รอผู้ใช้งานกดปุ่ม

  // พอกดปุ่มปุ๊บ ค่อยจดเวลาหยุด
  float stopTime = millis();
  float reactionTime_sec = (stopTime - startTime) / 1000.0;

  Serial.print("Reaction Time: ");
  Serial.print(reactionTime_sec);
  Serial.println(" Seconds");

  delay(3000);
}
