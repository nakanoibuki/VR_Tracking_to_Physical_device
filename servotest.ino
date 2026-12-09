#include <ESP32Servo.h>

Servo myServo1;
Servo myServo2;
Servo myServo3;
const int servo1 = 27; // サーボ信号線をつなぐGPIOピン
const int servo2 = 13; 
const int servo3 = 14;

void setup() {
  myServo1.attach(servo1);
  myServo2.attach(servo2);
  myServo3.attach(servo3);
}


void loop() {
  myServo1.write(90);    // 0度へ移動
  myServo2.write(0);
  myServo3.write(180);
  delay(1000);
  myServo1.write(0);    // 90度へ移動
  myServo2.write(90);
  myServo3.write(90);
  delay(1000);
  myServo1.write(90);
  myServo2.write(180);
  myServo3.write(0);
  delay(1000);
  myServo1.write(180);
  myServo2.write(90);
  myServo3.write(90);
  delay(1000);
}
