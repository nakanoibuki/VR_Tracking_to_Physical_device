#include <ESP32Servo.h>

// --- ピン割り当て ---
const int PIN_HEAD = 27;
const int PIN_LEFT_ARM = 13;
const int PIN_RIGHT_ARM = 14;

Servo servoMotorHead;
Servo servoMotorLeftArm;
Servo servoMotorRightArm;

// --- 角度とフィルタ設定 ---
float targetHeadAngle = 90.0f;
float targetLeftArmAngle = 90.0f;
float targetRightArmAngle = 90.0f;
float currentHeadAngle = 90.0f;
float currentLeftArmAngle = 90.0f;
float currentRightArmAngle = 90.0f;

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

float normalizeAngle(float angle) {
  while (angle < 0) angle += 180;
  while (angle >= 180) angle -= 180;
  return angle;
}

bool parseSerialPacket(String input) {
  input.trim();

  int firstComma = input.indexOf(',');
  int secondComma = input.indexOf(',', firstComma + 1);
  int thirdComma = input.indexOf(',', secondComma + 1);
  int fourthComma = input.indexOf(',', thirdComma + 1);

  if (firstComma <= 0 || secondComma <= firstComma ||
      thirdComma <= secondComma || fourthComma >= 0) {
    return false;
  }

  int state = input.substring(0, firstComma).toInt();
  if (state < Active || state > SerialTimeout) {
    return false;
  }

  currentState = (State)state;
  targetHeadAngle = normalizeAngle(input.substring(firstComma + 1, secondComma).toFloat());
  targetLeftArmAngle = normalizeAngle(input.substring(secondComma + 1, thirdComma).toFloat());
  targetRightArmAngle = normalizeAngle(input.substring(thirdComma + 1).toFloat());

  return true;
}

void setup() {
  Serial.begin(115200);
  servoMotorHead.attach(PIN_HEAD);
  servoMotorLeftArm.attach(PIN_LEFT_ARM);
  servoMotorRightArm.attach(PIN_RIGHT_ARM);

  servoMotorHead.write(currentHeadAngle);
  servoMotorLeftArm.write(currentLeftArmAngle);
  servoMotorRightArm.write(currentRightArmAngle);

}

void loop() {
  while (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    if (parseSerialPacket(input)) {
      noSerialTime = millis();
    }
  }

  if(currentState == Active){
    servoMotorHead.write(targetHeadAngle);
    currentHeadAngle = targetHeadAngle;
    servoMotorLeftArm.write(targetLeftArmAngle);
    currentLeftArmAngle = targetLeftArmAngle;
    servoMotorRightArm.write(targetRightArmAngle);
    currentRightArmAngle = targetRightArmAngle;
  }
  if(currentState == Fixed){
    servoMotorHead.write(currentHeadAngle);
    servoMotorLeftArm.write(currentLeftArmAngle);
    servoMotorRightArm.write(currentRightArmAngle);
  }
}