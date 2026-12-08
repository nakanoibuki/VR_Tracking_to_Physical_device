#include <ESP32Servo.h>

// --- ピン割り当て ---
const int PIN = 27;

Servo servoMotor;

// --- 角度とフィルタ設定 ---
float targetAngle = 90.0f;
float currentAngle = 90.0f;

// --- 状態遷移（ステートマシン）の定義 ---
enum State {
  Active = 0,       // トラッキング追従中
  Fixed = 1,        // 固定中
  Quit = 2,         // 終了
  Init = 3,         // 初期化
  SerialTimeout = 4 // タイムアウト
};
State currentState = Init;

unsigned long noSerialTime = 0;
const unsigned long TimeOut_Threshold = 1000; // 1秒データが来なければタイムアウト

void setup() {
  Serial.begin(115200);
  servoMotor.attach(PIN);

  servoMotor.write(currentAngle);
}

void loop() {
  bool dataReceived = false;

  while (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    int commaIndex = input.indexOf(',');
    if (commaIndex > 0) {
      currentState = (State)input.substring(0, commaIndex).toInt();
      
      targetAngle = (int)input.substring(commaIndex + 1).toFloat();

      while (targetAngle < 0) targetAngle += 180;
      while (targetAngle >= 180) targetAngle -= 180;

      dataReceived = true;
      noSerialTime = millis();
    }
  }

  if(currentState == Active){
    servoMotor.write(targetAngle);
    currentAngle = targetAngle;
  }
  if(currentState == Fixed){
    servoMotor.write(currentAngle);
  }
}