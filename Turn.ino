///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
void TurnLeft() {
   MotorStop(); delay(50);
   for(int x = 0; x < TurnSpeed; x+=12)
  {
    Motor(-x, x);
    delayMicroseconds(1500); 
  }
  delay(TurnDelayLeft);
  for(int x = TurnSpeed; x > 0; x-=12) 
  {
    Motor(-x, x);
    delayMicroseconds(1500); 
  }
  MotorStop(); delay(20);
}


void TurnRight() {
  MotorStop(); delay(50);
   for(int x = 0; x < TurnSpeed; x+=10)
  {
    Motor(x, -x);
    delayMicroseconds(1500); 
  }
  delay(TurnDelayRight);
  for(int x = TurnSpeed; x >0; x-=10) 
  {
    Motor(x, -x);
    delayMicroseconds(1500); 
  }
  MotorStop(); delay(20);
}


void SpinLL() {
  MotorStop(); delay(50);
   for(int x = 0; x < TurnSpeed; x+=10)
  {
    Motor(-x, x);
    delayMicroseconds(1500); 
  }
  delay(SpinTurnDelay);
  for(int x = TurnSpeed; x > 0; x-=10) 
  {
    Motor(-x, x);
    delayMicroseconds(1500); 
  }
  MotorStop(); delay(50);
}


void SpinRR() {
  MotorStop(); delay(50);
   for(int x = 0; x < TurnSpeed; x+=10)
  {
    Motor(x, -x);
    delayMicroseconds(1500); 
  }
  delay(SpinTurnDelay);
  for(int x = TurnSpeed; x >0; x-=10) 
  {
    Motor(x, -x);
    delayMicroseconds(1500); 
  }
  MotorStop(); delay(50);
}
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
