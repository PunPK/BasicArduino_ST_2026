int led1 = 12;
int led2 = 13;
int led3 = 14;
int sw1 = 25;
int sw2 = 26;
int sw3 = 27;

void setup() {
  Serial.begin(115200);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  pinMode(sw1, INPUT);
  pinMode(sw2, INPUT);
  pinMode(sw3, INPUT);

  Serial.println("=== WELCOME TO WHACK-A-MOLE ===");
}

void loop() {
  // สุ่มตำแหน่งของตุ่น (สุ่มเลข 1, 2 หรือ 3)
  // คำสั่ง random(1, 4) จะสุ่มเลขตั้งแต่ 1 จนถึงก่อน 4 (คือ 1, 2, 3)
  int activeMole = random(1, 4); 

  // 1.ตั้งค่าให้ดับทุกดวง
  digitalWrite(led1, ...);
  digitalWrite(led2, ...);
  digitalWrite(led3, ...);
  
  switch (activeMole) {
    case 1 :      // 2. ตั้งค่าให้ LED ดวงที่ 1 ติด
      digitalWrite(led1, ...);
      digitalWrite(led2, ...);
      digitalWrite(led3, ...);
      break;
    case 2 :      // 3. ตั้งค่าให้ LED ดวงที่ 2 ติด
      digitalWrite(led1, ...);
      digitalWrite(led2, ...);
      digitalWrite(led3, ...);
      break;
    case 3 :      // 4. ตั้งค่าให้ LED ดวงที่ 3 ติด
      digitalWrite(led1, ...);
      digitalWrite(led2, ...);
      digitalWrite(led3, ...);
      break;
  }

  Serial.print("Mole appeared at position: "); 
  Serial.println(activeMole);

  int pressedSwitch = 0; // ตัวแปรเก็บว่าผู้เล่นกดปุ่มไหน (0 คือยังไม่ได้กด)
  
  while (pressedSwitch == 0) {
    if (digitalRead(...) == LOW) {          // เมื่อปุ่มที่ 1 ถูกกด
      pressedSwitch = 1;
    }
    else if (digitalRead(...) == LOW) {     // เมื่อปุ่มที่ 2 ถูกกด
      pressedSwitch = 2; 
    }
    else if (digitalRead(...) == LOW) {     // เมื่อปุ่มที่ 3 ถูกกด
      pressedSwitch = 3; 
    }
  }

  // ตรรกศาสตร์การเปรียบเทียบ ตรวจสอบว่าปุ่มที่กดตรงกับไฟที่ติดไหม
  if (pressedSwitch == activeMole) {      // กรณีที่ 1: กดได้ถูกปุ่ม
    Serial.println("HIT!!");
    digitalWrite(led1, LOW); 
    digitalWrite(led2, LOW); 
    digitalWrite(led3, LOW);
    delay(400); 
  } 

  else {      // กรณีที่ 2: กดผิดปุ่ม
    Serial.println("MISS!! Wrong switch!");
    for (int i = 0; i < 3; i++) {             // สั่งไฟกระพริบเตือนพร้อมกัน 3 ครั้ง
      digitalWrite(led1, HIGH); 
      digitalWrite(led2, HIGH); 
      digitalWrite(led3, HIGH);
      delay(150);
      digitalWrite(led1, LOW);  
      digitalWrite(led2, LOW);  
      digitalWrite(led3, LOW);
      delay(150);
    }
  }
}
