////////////////////////////////////////
//Mootor Control POP32 by UNKNOW ROBOT//
////////////////////////////////////////
#define PWMA PA9
#define AIN1 PB15

#define PWMB PA8
#define BIN1 PB14

#define PWMC PA10
#define CIN1 PB13

#define PWMD PB4
#define DIN1 PB12


void Motor1(int speedmotor1) {
  bool dir1 = (speedmotor1 >= 0 ? true : false);
  speedmotor1 = abs(speedmotor1);
  if (speedmotor1 > 255) {
    speedmotor1 = 255;
  }
  analogWrite(PWMA, speedmotor1);
  digitalWrite(AIN1, !dir1);
}
void Motor2(int speedmotor2) {
  bool dir2 = (speedmotor2 >= 0 ? true : false);
  speedmotor2 = abs(speedmotor2);
  if (speedmotor2 > 255) {
    speedmotor2 = 255;
  }
  analogWrite(PWMB, speedmotor2);
  digitalWrite(BIN1, !dir2);
}

void Motor3(int speedmotor3) {
  bool dir3 = (speedmotor3 >= 0 ? true : false);
  speedmotor3 = abs(speedmotor3);
  if (speedmotor3 > 255) {
    speedmotor3 = 255;
  }
  analogWrite(PWMC, speedmotor3);
  digitalWrite(CIN1, !dir3);
}

void Motor4(int speedmotor4) {
  bool dir4 = (speedmotor4 >= 0 ? true : false);
  speedmotor4 = abs(speedmotor4);
  if (speedmotor4 > 255) {
    speedmotor4 = 255;
  }
  analogWrite(PWMD, speedmotor4);
  digitalWrite(DIN1, !dir4);
}

void Motor(int leftsp, int rightsp) {
  Motor1(leftsp);
  Motor2(leftsp);
  Motor3(rightsp+4);
  Motor4(rightsp+4);
}

void MotorStop() {
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
  analogWrite(PWMC, 0);
  analogWrite(PWMD, 0);
  delay(10);
}
