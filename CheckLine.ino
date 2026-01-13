///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
void CheckF() {
  int slow = 80;
  while (analog10(0) < Ref || analog10(3) < Ref) {
    if (analog10(0) > Ref) {
      Motor(-40, slow);
    }
    else if (analog10(3) > Ref) {
      Motor(slow, -40);
    }
    else {
      Motor(80, 80);
    }
    
  }
  Motor(-80, -80);
    delay(300);
}

void CheckB() {
  int slow = 80;
  while (analog10(4) < Ref || analog10(5) < Ref) {
    if (analog10(4) > Ref) {
      Motor(slow, -slow);
    }
    else if (analog10(5) > Ref) {
      Motor(-slow, slow);
    }
    else {
      Motor(-slow, -slow);
    }
  }
  MotorStop(); delay(50);
  Motor(150, 150);
  delay(BackCorner + 10);
}

void CheckB2(){
  CheckB(); GoNoCheck(100, 100, 's');  CheckB();
}

void CheckF2(){
  BackNoCheck(100, 150, 's'); CheckF(); BackNoCheck(100, 200, 's');
}
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

void FF(int Speed, int Time, char select) {
  Motor(CheckSpeed, CheckSpeed);
  delay(50);
  TrackTimer(Speed, Time);
  while (1) {
    Track(CheckSpeed, 55, 35);
    if (analog(1) > Ref || analog10(2) > Ref) {
      MotorStop();
      break;
    }
  }
  CheckF();
  if (select == 'r') {
    MotorStop(); delay(50);
    Motor(-150, -150);
    delay(BackCorner);
    MotorStop(); delay(20);
    TurnRight();
  } else if (select == 'l') {
    MotorStop(); delay(50);
    Motor(-150, -150);
    delay(BackCorner);
    MotorStop(); delay(20);
    TurnLeft();
  } else if (select == 's') {
    MotorStop();
  }
}

void BB(int Speed, int Time, char select) {
  Motor(-CheckSpeed, -CheckSpeed);
  delay(100);
  Motor(-Speed, -Speed);
  delay(Time);

  while (1) {
    Motor(-CheckSpeed, -CheckSpeed);
    if (analog10(4) > Ref || analog10(5) > Ref) {
      MotorStop();
      break;
    }
  }
  CheckB();
  if (select == 'r') {
    TurnRight();
  } else if (select == 'l') {
    TurnLeft();
  } else if (select == 's') {
    MotorStop();
  }
}

///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
void GoNoCheck(int spd, int Time, char select) {
  TrackTimer(spd, Time);
  MotorStop();
  delay(60);
  if (select == 'r') {
    TurnRight();
  } else if (select == 'l') {
    TurnLeft();
  } else if (select == 's') {
    MotorStop();
  }
}
void BackNoCheck(int spd, int Time, char select) {
  Motor(-spd, -spd);
  delay(Time);
  MotorStop();
  delay(60);
  if (select == 'r') {
    TurnRight();
  } else if (select == 'l') {
    TurnLeft();
  } else if (select == 's') {
    MotorStop();
  }
}
