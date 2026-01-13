#include <POP32.h>
int Ref = 0;
int BaseSpeed, TurnSpeed, FastSpeed, CheckSpeed, TurnDelayLeft, TurnDelayRight, SpinTurnDelay;
int BackCorner;
int MinVal[8];    // จำค่าต่ำสุด (ขาว)
int MaxVal[8];    // จำค่าสูงสุด (ดำ)
int RefVal[8];    // จำค่ากลาง (Ref) ของแต่ละตัว *เราจะใช้ตัวนี้แทน Ref เดิม*
// --- เพิ่มตัวแปรใหม่ตรงนี้ (Global Variables) ---
float pvYaw = 0;           // ตัวแปรเก็บค่ามุมจาก Gyro
uint8_t rxCnt = 0, rxBuf[8]; // ตัวแปรสำหรับอ่านค่า Serial Gyro
float Kp = 2.0;            // ค่า P สำหรับ PID
float Kd = 0.5;            // ค่า D สำหรับ PID
float last_error = 0;      // ตัวแปรเก็บ Error ครั้งก่อนหน้า
// ---------------------------------------------
////////////////////////////////////////////////////////////////////////
void setup() {
  Serial.begin(9600);
  Serial1.begin(115200); 
  delay(1000); // รอให้ไฟนิ่งจริงๆ
  
  // เรียกฟังก์ชันตั้งค่าใหญ่ (หุ่นต้องนิ่งห้ามจับ)
  Init_Gyro(); 
  OledSensor();  

  beep();
  oled.clear();
  // ...
  // ... (โค้ด setup เดิมของคุณ) ...


  Ref = 650;  //  500   // 600 //  650  // 700 // ค่าแสง

  CheckSpeed = 90;       //ความเร็วเข้าเช็ค
  BackCorner = 120;      //ค่าถอยอยู่กลางลู่

  TurnSpeed = 200;       //ความเร็วในการเลี้ยว
  TurnDelayRight = 140;  //เวลาในการเลี้ยว เลี้ยวเกินลดค่า เลี้ยวไม่ถึงเพิ่มค่า
  TurnDelayLeft = 140;   //เวลาในการเลี้ยว เลี้ยวเกินลดค่า เลี้ยวไม่ถึงเพิ่มค่า
  SpinTurnDelay = 260;   //เวลาในการใช้เลี้ยวกลับตัว spinLL spinRR

  servo(1, 85);
  
     // RUNPID();
  //  Program1();
  //  Program2();
     Program3();
  //  Program4();

}

void loop() {
  MotorStop();
   
  
  
}


///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
void OK() {
  MotorStop();
  sw_ok_press();
  beep(); delay(200);
}
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
void OledSensor(){
  while (1) {
    getIMU();
    oled.text(0, 0, "A0 = %d   ", analog10(0));
    oled.text(1, 0, "A1 = %d   ", analog10(1));
    oled.text(2, 0, "A2 = %d   ", analog10(2));
    oled.text(3, 0, "A3 = %d   ", analog10(3));
    oled.text(4, 0, "A4 = %d   ", analog10(4));
    oled.text(5, 0, "A5 = %d   ", analog10(5));
    oled.text(6, 0, "Yaw: %f     ", pvYaw);
    oled.show();
    if (SW_OK() == 1) {
      oled.clear();
      beep();
      delay(500);
      break;
    }
  }
}
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

void Kick() {
  MotorStop(); delay(100);
  servo(1, 85);
  delay(50);
  servo(1, 30);
  delay(300);
  servo(1, 85);
  delay(50);
}
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
void TrackTimer(int MotorSpeed, int totalTime) {
  unsigned long startTime  = millis();
  unsigned long endTime = startTime + totalTime;
  while (millis() <= endTime) {
    Track(MotorSpeed, 55,35);
  }
}
void Track(int spd , int spdl, int spdr) {
  if (analog10(0) > Ref && analog10(3) < Ref) {
    Motor(spd + spdl, spd - spdr); delay(20);
  } else if (analog10(0) < Ref && analog10(3) > Ref) {
    Motor(spd - spdr, spd + spdl); delay(20);
  } else {
    Motor(spd, spd);
  }
}
