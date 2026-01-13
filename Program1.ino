void Program1() {
  // 'l' = ตัวแปรเลี้ยวซ้าย
  // 'r' = ตัวแปรเลี้ยวขวา
  // 's' = ตัวแปรหยุด
  //  FF(ความเร็วเร่ง , เวลาในการเร่ง  , เจอเส้น หยุด หรือ เลี้ยว); เช่น FF(180, 300, 'r');
  //  CheckF(); เช็คหน้า
  //  CheckB(); เช็คหลัง
  //  CheckF2(); เช็คหน้า 2 ครั้ง
  //  CheckB2(); เช็คหลัง 2 ครั้ง
  //  GoNoCheck(150, 570, 'r');   เดินหน้าด้วยความเร็วที่กำหนด เวลา เมื่อสิ้นสุดให้เลี้ยวหรือ หยุด
  //  BackNoCheck(100, 400, 'l'); ถอยหลังด้วยความเร็วที่กำหนด เวลา เมื่อสิ้นสุดให้เลี้ยวหรือ หยุด
  //  SpinLL(); SpinRR(); กลับลำตัวหุ่นยนต์ไปทางด้านซ้ายหรือ ขวา
  //  Kick();  ปล่อยลูกบาศก์
  //  Motor(100,100); มอเตอร์ซ้าย และ ขวา เดินหน้าที่ความเร็ว 100 (ความเร็ว ใช้ได้ตั้งแต่ -255 ถึง 255)


  OK();
  delay(300);
  beep();
  Motor(100, 100); delay(500);
  FF(180, 300, 'r');
  CheckB();
  FF(180, 300, 'r');
  CheckB();
  FF(180, 150, 'r');
  CheckB();
  FF(180, 150, 'l');
  CheckB();
  FF(180, 300, 's');
  Kick();
  BackNoCheck(100, 460, 'l');
  CheckB(); //GoNoCheck(100, 100, 's');  CheckB();
  FF(180, 250, 's'); BackNoCheck(100, 150, 's'); CheckF();
  BackNoCheck(100, 360, 'l');

  FF(180, 300, 'r');
  CheckB(); CheckB();
  FF(180, 300, 'r');
  CheckB();
  FF(180, 400, 'r');
  CheckB();

  FF(180, 100, 's');
  Kick();

  BB(100, 0, 'r');
  CheckB();
  GoNoCheck(150, 480, 'r');
  CheckB();
  FF(180, 200, 'r');
  CheckB();
  FF(180, 300, 's');
  Kick();

  BackNoCheck(100, 250, 's');
  SpinLL();
  CheckB();


  FF(180, 300, 's');
  Kick();
  BackNoCheck(100, 460, 'l');
  CheckB();
  FF(180, 200, 'r'); //CheckF2(); TurnRight();
  FF(180, 100, 'l');
  CheckB();
  FF(180, 300, 'l');
  CheckB();
  GoNoCheck(150, 450, 'r');
  CheckB();

  FF(180, 200, 's'); CheckF2(); TurnRight();
  FF(180, 150, 'r');
  CheckB();
  FF(180, 150, 'l');
  CheckB();
  FF(180, 150, 'l');
  CheckB();
  FF(180, 300, 'l');
  CheckB();
  GoNoCheck(150, 700, 's');
}
