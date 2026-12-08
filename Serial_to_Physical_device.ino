#include <ESP32Servo.h>

// --- ピン割り当て ---
const int PIN = 27;

Servo currentAngle;

// --- 角度とフィルタ設定 ---
int targetAngle = 90, currentAngle = 90;

// --- 状態遷移（ステートマシン）の定義 ---
enum State {
  Active,       // トラッキング追従中
  Fixed,      // 固定中
  Quit,     // 終了
  Init,        // 初期化
  SerialTimeout  // タイムアウト
};
State currentState = Init;

unsigned long noSerialTime = 0;
const unsigned long TimeOut_Threshold = 1000; // 1秒データが来なければタイムアウト

void setup() {
  Serial.begin(115200);
  servoAngle.attach(PIN);

  servoAngle.write(currentAngle);
}

void loop() {
  bool dataReceived = false;

  while (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();


    int commaIndex = input.indexOf(',');
    if (commaIndex > 0) {
      currentState = (State)input.substring(0, commaIndex).toInt();
      targetAngle = input.substring(commaIndex + 1).toInt();

      // 可動域リミッター（物理破損防止）
      targetPitch = constrain(targetPitch, 0, 180);
      targetYaw   = constrain(targetYaw, 0, 180);

      dataReceived = true;
      noSerialTime = 0;
    }
  }


}