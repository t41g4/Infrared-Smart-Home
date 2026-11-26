// 確認用プログラム 1：電源レールの電圧（テスターがないとき）（Issue #2）
// 環境：check_power　手順と合格条件：docs/test-checklist.md
//
// 1kΩ の抵抗3本で、測りたいレールの電圧を3分の1にして GPIO32 に入れ、ESP32 のアナログ入力で測る。
// 測るレールを変えるときは、1本目の抵抗につながるジャンパワイヤだけを挿し替える（5Vと3.3Vのレールは離れているため）。
// 1秒ごとに、レールの電圧と「5Vのレール」「3.3Vのレール」のどちらに見えるかを表示する。
//
//   測りたいレール ─ ジャンパワイヤ ─ 1kΩ ─ 1kΩ ─┬─ 1kΩ ─ GND
//                                              └─ GPIO32
//
// 注意：GPIO32 は、必ず2本目と3本目の抵抗の間につなぐ。5Vのレールに直接つなぐと ESP32 が壊れる。
// 抵抗の誤差（±5%）とアナログ入力の誤差があるので、値は数%ずれる。5V・3.3V・0V の区別には十分。
#include <Arduino.h>

constexpr uint8_t kSensePin = 32;           // 測る間だけ使うピン（ADC1。pins.md の「空いているピン」）
constexpr float kDividerRatio = 3.0f;       // (1kΩ + 1kΩ + 1kΩ) ÷ 1kΩ
constexpr int kSamples = 32;                // 平均をとる回数（ばらつきを減らす）
constexpr uint32_t kIntervalMs = 1000;      // 表示する間隔

// レールの電圧から、どのレールに見えるかを返す
const char* judge(float volts) {
  if (volts < 0.5f) return "0V：レールにつながっていない、または抵抗の配線が外れている";
  if (volts >= 3.0f && volts <= 3.6f) return "3.3Vのレール";
  if (volts >= 4.3f && volts <= 5.6f) return "5Vのレール";
  return "想定外の電圧：配線と抵抗の値を確かめる";
}

void setup() {
  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== 確認用 1：電源レールの電圧 ===");
  Serial.printf("GPIO%u の電圧を測り、%.0f 倍してレールの電圧として表示します。\n", kSensePin, kDividerRatio);
  Serial.println("測るレールを変えるときは、USBを抜いてから、1本目の抵抗につながるジャンパワイヤを挿し替えてください。");
  Serial.println();

  analogSetPinAttenuation(kSensePin, ADC_11db);  // 約3.1Vまで測れる設定（いちばん広い範囲）
}

void loop() {
  uint32_t sumMillivolts = 0;
  for (int i = 0; i < kSamples; i++) {
    sumMillivolts += analogReadMilliVolts(kSensePin);
    delay(2);
  }
  const float pinVolts = sumMillivolts / (float)kSamples / 1000.0f;
  const float railVolts = pinVolts * kDividerRatio;

  Serial.printf("GPIO%u：%.3f V → レール：%.2f V（%s）\n", kSensePin, pinVolts, railVolts, judge(railVolts));
  delay(kIntervalMs);
}
