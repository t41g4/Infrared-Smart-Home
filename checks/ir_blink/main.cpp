// 確認用プログラム 3：赤外線LEDの点滅
// 環境：check_ir_blink　手順と合格条件：docs/test-checklist.md
//
// GPIO4 を 0.5 秒ごとに HIGH／LOW にして、トランジスタ Q1 経由で赤外線LEDを点滅させる。
// 赤外線は目に見えないので、スマホのカメラ越しに LED を見る（紫っぽく光って見える）。
// 機種によっては赤外線が写らないカメラもある（背面カメラに多い）。写らなければ前面カメラも試す。
//
// 注意：LEDを点けっぱなしにしない。
//   47Ω の抵抗に約68mA流れ続けると、抵抗で約0.22W を使い、1/4W 抵抗の上限に近くなって熱くなる。
//   0.5 秒ずつの点滅なら問題ない。本番の赤外線信号も短いパルスなので問題ない。
#include <Arduino.h>

#include "config.h"

constexpr uint32_t kOnMs = 500;   // 点灯している時間
constexpr uint32_t kOffMs = 500;  // 消えている時間

void setup() {
  // 起動直後に LED が点きっぱなしにならないよう、最初に LOW にする
  pinMode(config::kIrLedPin, OUTPUT);
  digitalWrite(config::kIrLedPin, LOW);

  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== 確認用 3：赤外線LEDの点滅 ===");
  Serial.printf("送信ピン：GPIO%u。0.5秒ごとに点滅します。スマホのカメラ越しに LED を見てください。\n",
                config::kIrLedPin);
}

void loop() {
  digitalWrite(config::kIrLedPin, HIGH);
  Serial.println("点灯");
  delay(kOnMs);

  digitalWrite(config::kIrLedPin, LOW);
  Serial.println("消灯");
  delay(kOffMs);
}
