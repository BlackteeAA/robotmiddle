// --- ใส่ไว้บนสุดของไฟล์ PID.ino (ก่อน setup) ---
float raw_yaw = 0;        // จำค่าดิบจากเซนเซอร์ (-180 ถึง 180)
float yaw_offset = 0;     // ตัวทดรอบ (360, 720, ...)
float last_raw_yaw = 0;   // จำค่าครั้งก่อนหน้า ไว้เทียบหาจุดกระโดด
// -------------------------------------------------------------
// ฟังก์ชันนี้เรียกแค่ครั้งเดียวใน setup() เท่านั้น!
// เพื่อตั้งค่าเริ่มต้นตอนหุ่นนิ่งๆ
// -------------------------------------------------------------
void Init_Gyro() {
  Serial1.write(0XA5); Serial1.write(0X54); delay(200);
  Serial1.write(0XA5); Serial1.write(0X55); delay(200);
  Serial1.write(0XA5); Serial1.write(0X52); delay(100);
  
  // รีเซ็ตตัวแปรนับรอบด้วย
  raw_yaw = 0;
  yaw_offset = 0;
  last_raw_yaw = 0;
  pvYaw = 0;
}

void zeroYaw() {
  // ส่งแค่ 0x52 (Reset Heading) ตัวเดียวพอ ห้ามส่ง 0x54
  Serial1.write(0XA5); Serial1.write(0X52); 
  delay(50); // รอแป๊บเดียวพอ
}

// -------------------------------------------------------------
// แก้ไขฟังก์ชันอ่านค่า (เผื่อไว้)
// -------------------------------------------------------------
bool getIMU() {
  while (Serial1.available()) {
    rxBuf[rxCnt] = Serial1.read();
    if (rxCnt == 0 && rxBuf[0] != 0xAA) return false;
    rxCnt++;
    if (rxCnt == 8) { 
      rxCnt = 0;
      if (rxBuf[0] == 0xAA && rxBuf[7] == 0x55) { 
        // 1. อ่านค่าดิบมาก่อน (-180 ถึง 180)
        raw_yaw = (int16_t)(rxBuf[1] << 8 | rxBuf[2]) / 100.f;

        // 2. เช็คการกระโดดของค่า (Detect Wrap-around)
        // ถ้าค่ากระโดดจาก -179 ไป +179 (ผลต่างเกิน 300)
        if (raw_yaw - last_raw_yaw > 300) {
          yaw_offset -= 360; 
        }
        // ถ้าค่ากระโดดจาก +179 ไป -179
        else if (raw_yaw - last_raw_yaw < -300) {
          yaw_offset += 360;
        }

        // 3. รวมร่าง! เอาค่าดิบ + ค่ารอบที่ทดไว้
        pvYaw = raw_yaw + yaw_offset;
        
        // จำค่าไว้เทียบรอบหน้า
        last_raw_yaw = raw_yaw;
        
        return true;
      }
    }
  }
  return false;
}



void F_Gyro(int speed, int time_ms) {
  // 1. อ่านค่ามุมปัจจุบัน เพื่อใช้เป็นเป้าหมายในการล็อกทิศ
  // (หุ่นหันหน้าไปทางไหน ก็จะพยายามรักษาทิศนั้นไว้)
  float target_angle = pvYaw; 
  
  unsigned long startTime = millis();
  float last_error_f = 0;

  while (millis() - startTime < time_ms) {
    getIMU(); 
    
    // คำนวณ Error จาก "มุมเป้าหมาย" (ไม่ใช่ 0 แล้ว)
    float error = target_angle - pvYaw; 
    
    float P = error * Kp;
    float D = (error - last_error_f) * Kd;
    
    int correction = (int)(P + D);
    
    // Limit correction
    if (correction > speed) correction = speed;
    if (correction < -speed) correction = -speed;

    last_error_f = error;

    // ถ้ามอเตอร์หมุนผิดทาง ให้สลับบวกลบตรงนี้
    Motor(speed - correction, speed + correction); 
  }
  Motor(-10,-10);
  delay(10);
  MotorStop();
}


// ==========================================================
// เลี้ยวขวาแบบสัมพัทธ์ (Relative Turn Right)
// ไม่ง้อ zeroYaw() ใช้วิธีจำค่าปัจจุบันแล้วลบไป 90
// ==========================================================
void TR_Gyro() {
  MotorStop(); delay(50); // พักสั้นๆ

  // 1. จำค่าเริ่มต้น
  for(int i=0; i<5; i++) { getIMU(); delay(2); }
  float start_angle = pvYaw;
  
  // 2. คำนวณจุดเป้าหมาย
  float target_angle = start_angle - 80.0; // เป้าหมายจบ (เลี้ยว 90)
  float slow_point   = target_angle + 30.0; // จุดที่จะเริ่มเบาเครื่อง (เหลืออีก 30 องศาจะถึง)

  // ------------------------------------------------
  // STEP 1: หมุนเร็ว (Fast) ช่วงต้น
  // หมุนจนกว่าจะถึงจุดชะลอ (slow_point)
  // ------------------------------------------------
  while (pvYaw > slow_point) {
    getIMU();
    Motor(150, -150); // ใส่ความเร็วสูงได้เลย (เช่น 100-150)
  }

  // ------------------------------------------------
  // STEP 2: หมุนช้า (Slow) ช่วงปลาย
  // ค่อยๆ คลานเข้าเส้นชัย เพื่อลดอาการรับค่าไม่ทัน
  // ------------------------------------------------
  while (pvYaw > target_angle) {
    getIMU();
    Motor(50, -50);   // ความเร็วต่ำๆ เพื่อความแม่น (เช่น 30-50)
  }

  // 3. จบงาน
  Motor(10, -10); delay(50); // เบรกสั้นๆ
  MotorStop(); delay(100);
}
// ==========================================================
// เลี้ยวซ้ายแบบสัมพัทธ์ (Relative Turn Left)
// ==========================================================
void TL_Gyro() {
  MotorStop(); delay(100);

  // 1. จำค่ามุมเริ่มต้น
  for(int i=0; i<5; i++) { getIMU(); delay(2); }
  float start_angle = pvYaw;

  // 2. คำนวณเป้าหมาย (ค่าปัจจุบัน + 180)
  float target_angle = start_angle + 80.0;
  
  // จุดชะลอความเร็ว
  float slow_point   = target_angle - 45.0; 

  // --- STEP 1: หมุนเร็ว ---
  while (pvYaw < slow_point) {
    getIMU();
    Motor(-150, 150); 
  }

  // --- STEP 2: หมุนช้า ---
  while (pvYaw < target_angle) {
    getIMU();
    Motor(-50, 50);   
  }

  // 3. เบรก
  Motor(-10, 10); delay(100);
  MotorStop(); delay(200);
}


void UL() {
  MotorStop(); delay(100);

  // 1. จำค่ามุมเริ่มต้น
  for(int i=0; i<5; i++) { getIMU(); delay(2); }
  float start_angle = pvYaw;

  // 2. คำนวณเป้าหมาย (ค่าปัจจุบัน + 180)
  float target_angle = start_angle + 180.0;
  
  // จุดชะลอความเร็ว
  float slow_point   = target_angle - 45.0; 

  // --- STEP 1: หมุนเร็ว ---
  while (pvYaw < slow_point) {
    getIMU();
    Motor(-120, 120); 
  }

  // --- STEP 2: หมุนช้า ---
  while (pvYaw < target_angle) {
    getIMU();
    Motor(-40, 40);   
  }

  // 3. เบรก
  Motor(10, -10); delay(100);
  MotorStop(); delay(200);
}

void Debug_TR_Gyro() {
  // ------------------------------------------
  // STEP 1: ก่อนทำอะไรเลย ค่าเป็นเท่าไหร่?
  // ------------------------------------------
  MotorStop();
  oled.clear();
  oled.text(0, 0, "1.Start Value");
  getIMU(); // อ่านค่าปัจจุบัน
  oled.text(2, 0, "Yaw: %f", pvYaw);
  oled.text(6, 0, "[Press OK]");
  oled.show();
  while(!SW_OK()); while(SW_OK()); // รอการกดปุ่ม OK
  beep();

  // ------------------------------------------
  // STEP 2: สั่ง Reset และ ล้างค่า (Cleaning)
  // ------------------------------------------
  oled.clear(); oled.text(0,0,"2.Resetting..."); oled.show();
  
  zeroYaw();      
  delay(200);     

  // ล้าง Buffer
  while(Serial1.available()) Serial1.read();
  
  // ลูปเช็คจนกว่าจะเป็น 0 (Wait for Zero)
  int timeout = 0;
  do {
    getIMU(); 
    delay(2);
    timeout++;
  } while (abs(pvYaw) > 2.0 && timeout < 500);
  
  // บังคับค่าตัวแปร
  pvYaw = 0.0;

  // ------------------------------------------
  // STEP 3: เช็คหลัง Reset (จุดชี้ชะตา!)
  // ------------------------------------------
  // ตรงนี้ค่าต้องเป็น 0.00 เท่านั้น! ถ้าเป็น 90 แสดงว่า Reset พัง
  oled.clear();
  oled.text(0, 0, "3.After Reset");
  getIMU(); 
  oled.text(2, 0, "Yaw: %f", pvYaw); 
  oled.text(4, 0, "(Must be 0)");
  oled.text(6, 0, "[Press OK]");
  oled.show();
  while(!SW_OK()); while(SW_OK()); // รอการกดปุ่ม OK
  beep();

  // ------------------------------------------
  // STEP 4: เริ่มหมุนจริง (Real-time View)
  // ------------------------------------------
  oled.clear();
  oled.text(0, 0, "4.Turning...");
  
  // หมุนขวา (ค่าต้องลดลงเป็นลบ)
  while (pvYaw > -85) { 
    getIMU();
    
    // โชว์ค่าตอนหมุนสดๆ
    oled.text(2, 0, "Now: %f  ", pvYaw);
    oled.show();
    
    // *หมุนช้าๆ* เพื่อให้ดูทัน
    Motor(60, -60);   
  }

  // ------------------------------------------
  // STEP 5: จบงาน ค่าสุดท้ายคือเท่าไหร่?
  // ------------------------------------------
  Motor(-50, 50); delay(100); // เบรก
  MotorStop();
  
  oled.clear();
  oled.text(0, 0, "5.Finish!");
  getIMU();
  oled.text(2, 0, "End: %f", pvYaw);
  oled.text(6, 0, "[Press OK]");
  oled.show();
  while(!SW_OK()); while(SW_OK()); // รอการกดปุ่ม OK
  beep();
}