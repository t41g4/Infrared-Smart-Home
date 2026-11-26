// 確認用プログラム 6：人感センサー LD2410C の OUT（Issue #5）
// 環境：check_ld2410c　手順と合格条件：docs/test-checklist.md
//
// LD2410C の OUT（人がいると HIGH）を読み、変わるたびに時刻つきで表示する。
// 1分ごとに、在室だった割合・不在になった回数・最長の不在をまとめて表示する。
// じっとしている試験（椅子で30分、ベッドで1時間）では、「不在になった回数」が見失った回数になる。
//
// キー操作（シリアルモニタで押す。Enter は不要）：
//   r … 記録をリセットして、試験を始め直す（四隅、椅子、ベッドなど、試験ごとに押す）
//
// LD2410C は、人がいなくなってから「無人持続時間」（アプリ HLKRadarTool で設定）が過ぎると LOW になる。
// 電源を入れた直後の数秒は、値が安定しないことがある。
#include <Arduino.h>

#include "config.h"

constexpr uint32_t kPollMs = 50;            // OUT を読む間隔
constexpr uint32_t kSummaryMs = 60 * 1000;  // まとめを表示する間隔

bool present = false;
uint32_t trialStartMs = 0;     // 試験を始めた時刻
uint32_t stateSinceMs = 0;     // いまの状態になった時刻
uint32_t presentTotalMs = 0;   // 在室だった時間の合計（いまの区間を除く）
uint32_t absentCount = 0;      // 在室 → 不在 になった回数
uint32_t longestAbsentMs = 0;  // 最長の不在（いまの区間を除く）
uint32_t lastSummaryMs = 0;

// ミリ秒を「時:分:秒」の文字にする
String formatDuration(uint32_t ms) {
  const uint32_t totalSeconds = ms / 1000;
  char text[16];
  snprintf(text, sizeof(text), "%02lu:%02lu:%02lu", (unsigned long)(totalSeconds / 3600),
           (unsigned long)(totalSeconds / 60 % 60), (unsigned long)(totalSeconds % 60));
  return String(text);
}

void startTrial() {
  const uint32_t now = millis();
  present = digitalRead(config::kPresencePin) == HIGH;
  trialStartMs = now;
  stateSinceMs = now;
  presentTotalMs = 0;
  absentCount = 0;
  longestAbsentMs = 0;
  lastSummaryMs = now;
  Serial.printf("---- 試験開始（いまの状態：%s）----\n", present ? "在室" : "不在");
}

void printSummary() {
  const uint32_t now = millis();
  const uint32_t elapsed = now - trialStartMs;
  const uint32_t current = now - stateSinceMs;
  const uint32_t presentMs = presentTotalMs + (present ? current : 0);
  uint32_t longest = longestAbsentMs;
  if (!present && current > longest) {
    longest = current;  // いま不在が続いているなら、それも含める
  }
  const float percent = elapsed > 0 ? 100.0f * presentMs / elapsed : 0;
  Serial.printf("[経過 %s] 在室 %.0f%%　不在になった回数 %lu　最長の不在 %s　いま：%s\n",
                formatDuration(elapsed).c_str(), percent, (unsigned long)absentCount,
                formatDuration(longest).c_str(), present ? "在室" : "不在");
}

void setup() {
  // OUT は LD2410C が HIGH／LOW を出すので、プルダウンは配線が外れたときの保険
  pinMode(config::kPresencePin, INPUT_PULLDOWN);

  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== 確認用 6：人感センサー LD2410C ===");
  Serial.printf("OUT：GPIO%u（人がいると HIGH）\n", config::kPresencePin);
  Serial.println("近づいたり離れたりして、在室・不在が切り替わるか確かめてください。r で試験を始め直します。");
  Serial.println();
  startTrial();
}

void loop() {
  while (Serial.available() > 0) {
    if (Serial.read() == 'r') {
      startTrial();
    }
  }

  const uint32_t now = millis();
  const bool nowPresent = digitalRead(config::kPresencePin) == HIGH;
  if (nowPresent != present) {
    const uint32_t duration = now - stateSinceMs;
    if (present) {
      presentTotalMs += duration;
      absentCount++;
    } else {
      longestAbsentMs = max(longestAbsentMs, duration);
    }
    present = nowPresent;
    stateSinceMs = now;
    Serial.printf("[経過 %s] %s（その前の状態は %s 続いた）\n", formatDuration(now - trialStartMs).c_str(),
                  present ? "在室（HIGH）" : "不在（LOW）", formatDuration(duration).c_str());
  }

  if (now - lastSummaryMs >= kSummaryMs) {
    lastSummaryMs = now;
    printSummary();
  }

  delay(kPollMs);
}
