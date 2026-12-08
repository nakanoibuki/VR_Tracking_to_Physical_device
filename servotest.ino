#include <ESP32Servo.h>

Servo myServo;
const int servoPin = 27; // サーボ信号線をつなぐGPIOピン

void setup() {
  myServo.attach(servoPin); // デフォルトは544〜2400usのパルス幅
}

void loop() {
  myServo.write(90);    // 0度へ移動
  delay(1000);
  myServo.write(0);   // 90度へ移動
  delay(1000);
  myServo.write(90);  // 180度へ移動
  delay(1000);
  myServo.write(180);
  delay(1000);
}
