// 確認用プログラム 2：赤外線受信（Issue #3）
// 環境：check_ir_recv　手順と合格条件：docs/test-checklist.md
//
// リモコンを受信モジュールに向けてボタンを押すと、信号の規格と値をシリアルモニタに表示する。
// IRremoteESP8266 のサンプル IRrecvDumpV2 と同じ設定（受信バッファ大きめ、エアコン向け）にしてある。
//
// 表示の見方：
//   Protocol  … 規格（NEC、PANASONIC など）。UNKNOWN なら規格が分からなかった
//   Code      … 信号の値。同じボタンなら、押すたびに同じ値になるはず
//   ir_send 用 … checks/ir_send/main.cpp の kCodes にそのまま貼れる1行
//   uint16_t rawData[...] … 生の信号（オンとオフの長さの並び）。UNKNOWN やエアコンのときに使う
#include <Arduino.h>
#include <IRac.h>
#include <IRrecv.h>
#include <IRremoteESP8266.h>
#include <IRutils.h>

#include "config.h"

// 受信バッファの大きさ。エアコンの信号は長いので大きめにする
constexpr uint16_t kCaptureBufferSize = 1024;
// 信号の切れ目とみなす無音の長さ（ミリ秒）。エアコン向けの値
constexpr uint8_t kRecvTimeoutMs = 50;
// これより短い規格不明の信号は、ノイズとして無視する
constexpr uint16_t kMinUnknownSize = 12;

IRrecv irrecv(config::kRecvPin, kCaptureBufferSize, kRecvTimeoutMs, true);
decode_results results;
uint32_t receivedCount = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== 確認用 2：赤外線受信 ===");
  Serial.printf("受信ピン：GPIO%u　IRremoteESP8266 v%s\n", config::kRecvPin, _IRREMOTEESP8266_VERSION_STR);
  Serial.println("リモコンを受信モジュールに向けて、ボタンを1回ずつ押してください。");
  Serial.println("同じボタンを3回押して、毎回同じ値になるかも確かめます。");
  Serial.println();

  irrecv.setUnknownThreshold(kMinUnknownSize);
  irrecv.enableIRIn();
}

void loop() {
  if (!irrecv.decode(&results)) {
    return;
  }

  receivedCount++;
  const uint32_t now = millis();
  Serial.printf("---- 受信 %lu 回目（起動から %lu.%03lu 秒）----\n", (unsigned long)receivedCount,
                (unsigned long)(now / 1000), (unsigned long)(now % 1000));

  if (results.overflow) {
    Serial.printf("注意：信号が長すぎて、受信バッファ（%u）に入りきらなかった\n", kCaptureBufferSize);
  }

  // 規格と値
  Serial.print(resultToHumanReadableBasic(&results));

  // エアコンの信号なら、設定の中身（温度、モードなど）を表示する
  const String acText = IRAcUtils::resultAcToString(&results);
  if (acText.length() > 0) {
    Serial.println("エアコンの設定：" + acText);
  }

  // checks/ir_send/main.cpp の kCodes に貼るための1行（照明など、値で送れる信号のとき）
  if (results.repeat) {
    Serial.println("ir_send 用：長押ししたときの繰り返しの信号なので使わない。ボタンは短く押す");
  } else if (results.decode_type != decode_type_t::UNKNOWN && !hasACState(results.decode_type)) {
    Serial.printf("ir_send 用：{\"ボタン名\", decode_type_t::%s, 0x%s, %u, nullptr, 0},\n",
                  typeToString(results.decode_type).c_str(),
                  uint64ToString(results.value, 16).c_str(), results.bits);
  } else {
    Serial.println("ir_send 用：値では送れないので、下の rawData（生の信号）を使う");
  }

  // 生の信号と、ソースコードの形の値
  Serial.println(resultToSourceCode(&results));
  Serial.println();
  yield();
}
