#include <Stepper.h>

// --- 設定區 ---
// 根據實測：2000 步剛好旋轉一圈 (360度)
const int stepsPerRevolution = 2000; 

/**
 * 初始化步進馬達物件
 * 參數 1: 馬達基本步數 (通常設為 200)
 * 參數 2-5: 接腳順序，必須對應馬達相位 A, A-, B, B-
 * 根據電路圖 1000006206.jpg 的接法：
 * Pin 52 -> A
 * Pin 50 -> A-
 * Pin 51 -> B
 * Pin 53 -> B-
 */
Stepper myStepper(200, 52, 50, 51, 53);

void setup() {
  // 設定旋轉速度為 60 RPM (每分鐘 60 圈，即 1 秒轉一圈)
  myStepper.setSpeed(60); 
  
  // 開啟序列埠通訊，鮑率設為 9600，用於在電腦上監看狀態
  Serial.begin(9600);
  Serial.println("System Ready: Stepper Motor Control");
}

void loop() {
  // 1. 順時針旋轉一圈
  Serial.println("Action: Clockwise 360 degrees");
  myStepper.step(stepsPerRevolution); // 正數 = 順時針
  
  // 停止 2 秒
  delay(2000); 

  // 2. 逆時針旋轉一圈
  Serial.println("Action: Counter-Clockwise 360 degrees");
  myStepper.step(-stepsPerRevolution); // 負數 = 逆時針
  
  // 停止 2 秒後進入下一個循環
  delay(2000); 
}
