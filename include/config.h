// config.h — 秘密ではない設定（Gitに入れる）
// 値の意味と決めた理由は docs/behavior.md と docs/pins.md を参照。
// パスワードや鍵は secrets.h に書く（このファイルには書かない）。
#pragma once

#include <stdint.h>

namespace config {

// ---- ピン（docs/pins.md と一致させる）----
constexpr uint8_t kIrLedPin    = 4;   // 赤外線送信（R2 1kΩ → Q1のベース）
constexpr uint8_t kRecvPin     = 14;  // 赤外線受信（OSRB38C9AA の OUT）
constexpr uint8_t kPresencePin = 27;  // 人感センサー LD2410C の OUT（在室で HIGH）
constexpr uint8_t kI2cSda      = 21;  // BH1750 の SDA
constexpr uint8_t kI2cScl      = 22;  // BH1750 の SCL
constexpr uint8_t kRadarRxPin  = 16;  // LD2410C の TX につなぐ（UARTを使うときだけ）
constexpr uint8_t kRadarTxPin  = 17;  // LD2410C の RX につなぐ（UARTを使うときだけ）

// ---- 照度 ----
constexpr float kDarkLux = 50.0f;  // これ以下なら「暗い」。入室時の自動点灯の判断だけに使う

// ---- 不在 ----
constexpr uint32_t kAutoOffAbsenceMinutes         = 10;  // 不在がこの時間続いたら自動で消す
constexpr uint32_t kSuppressReleaseAbsenceMinutes = 5;   // 昼間、不在がこの時間続いたら自動点灯の停止を解除する

// ---- 夜間（日本時間）----
constexpr int kNightStartHour = 0;  // 夜間の始まり。点灯していたら一度だけ常夜灯にする
constexpr int kNightEndHour   = 7;  // 夜間の終わり。停止を解除し、在室なら一度だけ通常で点ける

// ---- 時刻 ----
constexpr char kTimeZone[]     = "JST-9";        // 日本時間
constexpr char kNtpServer1[]   = "ntp.nict.jp";
constexpr char kNtpServer2[]   = "pool.ntp.org";  // 予備
constexpr uint32_t kNtpRetryMinutes = 5;          // 時刻が取れるまで、この間隔で取り直す
constexpr uint32_t kNtpResyncHours  = 24;         // 取れたあとは、この間隔でずれを直す

// ---- 赤外線 ----
constexpr uint32_t kIrCommandGapMs    = 1000;  // 続けて送るときの間隔（点灯 → 全灯など）。試験で調整する
constexpr uint32_t kIrSelfEchoIgnoreMs = 500;  // 自分が送った直後に受信した信号を無視する時間

// ---- Alexa の明るさの指定 ----
constexpr int kNightLightMaxBrightness = 20;  // 明るさの指定がこれ以下なら常夜灯、それより上なら全灯

}  // namespace config
