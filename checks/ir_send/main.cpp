// 確認用プログラム 4：赤外線送信（Issue #4）
// 環境：check_ir_send　手順と合格条件：docs/test-checklist.md
//
// 確認用 2（check_ir_recv）で読み取った信号を、シリアルモニタからのキー操作で送る。
// 確かめること：
//   - 照明が反応するか（点灯・消灯・常夜灯・全灯）。30°と100°のLEDで届き方を比べる
//   - 「点灯 → 全灯」を続けて送るときの間隔（config.h の kIrCommandGapMs）が足りているか
//   - 自分が送った信号を、受信モジュールが拾ってしまうか（config.h の kIrSelfEchoIgnoreMs）
//
// キー操作（シリアルモニタで押す。Enter は不要）：
//   1〜9 … その番号の信号を送る
//   g    … 「点灯 → 全灯」を、いまの間隔を空けて続けて送る
//   + -  … 間隔を 100 ミリ秒ずつ増やす・減らす
//   l    … 信号の一覧をもう一度表示する
#include <Arduino.h>
#include <IRrecv.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <IRutils.h>

#include "config.h"

// ===================================================================
// ここに、確認用 2（check_ir_recv）で読み取った信号を書く
// ===================================================================
//
// 値で送れる信号（照明など）：
//   check_ir_recv が表示した「ir_send 用：」の行をコピーして、その行と置き換え、"ボタン名" を書き換える。
//   例：{"点灯", decode_type_t::NEC, 0x41B6659A, 32, nullptr, 0},
//
// 値で送れない信号（Protocol が UNKNOWN のときや、エアコン）：
//   1. check_ir_recv が表示した「uint16_t rawData[...] = {...};」を、下の「生の信号」の場所に貼り、
//      名前を kRawAcOff のように変える
//   2. kCodes に {"エアコン停止", decode_type_t::UNKNOWN, 0, 0, kRawAcOff, lengthOf(kRawAcOff)}, と書く
//
// 値が入っていない行（UNKNOWN で生の信号もない行）は「未設定」と表示され、送らない。

// ---- 生の信号（必要なときだけ）----
// const uint16_t kRawAcOff[] = {3400, 1750, 400, 1300, ...};

struct IrCode {
  const char* name;       // ボタンの名前（表示用）
  decode_type_t type;     // 規格。生の信号で送るときは UNKNOWN
  uint64_t value;         // 規格で送るときの値
  uint16_t bits;          // 規格で送るときのビット数
  const uint16_t* raw;    // 生の信号で送るときの配列。規格で送るときは nullptr
  uint16_t rawLength;     // 生の信号の長さ
};

// 配列の長さを数える（生の信号を書くときに使う）
template <size_t N>
constexpr uint16_t lengthOf(const uint16_t (&)[N]) {
  return N;
}

const IrCode kCodes[] = {
    {"点灯", decode_type_t::UNKNOWN, 0, 0, nullptr, 0},
    {"消灯", decode_type_t::UNKNOWN, 0, 0, nullptr, 0},
    {"常夜灯", decode_type_t::UNKNOWN, 0, 0, nullptr, 0},
    {"全灯", decode_type_t::UNKNOWN, 0, 0, nullptr, 0},
    // エアコンへの届き方を比べるときは、ここに「エアコン停止」などを足す
};

// 「g」で続けて送る2つの信号の名前（behavior.md の「信号の送り方」）
constexpr char kSequenceFirst[] = "点灯";
constexpr char kSequenceSecond[] = "全灯";

// 照明が反応しないときは 1 にして、同じ信号を2回続けて送ってみる
constexpr uint16_t kSendRepeat = 0;
// 生の信号を送るときの搬送波の周波数（kHz）。受信モジュール OSRB38C9AA と同じ 38kHz
constexpr uint16_t kRawFrequencyKHz = 38;
// 送ったあと、この時間内に受信した信号は「自分の信号を拾った」可能性が高いとして表示する
constexpr uint32_t kEchoWindowMs = 2000;
// ===================================================================

constexpr size_t kCodeCount = sizeof(kCodes) / sizeof(kCodes[0]);

// 受信の設定は check_ir_recv と同じにする
constexpr uint16_t kCaptureBufferSize = 1024;
constexpr uint8_t kRecvTimeoutMs = 50;
constexpr uint16_t kMinUnknownSize = 12;

IRsend irsend(config::kIrLedPin);
IRrecv irrecv(config::kRecvPin, kCaptureBufferSize, kRecvTimeoutMs, true);
decode_results results;

uint32_t gapMs = config::kIrCommandGapMs;  // 「g」で使う間隔。+ - で変えられる
uint32_t lastSendEndMs = 0;                 // 最後に送り終わった時刻
bool hasSent = false;

bool isSet(const IrCode& code) {
  return code.raw != nullptr || code.type != decode_type_t::UNKNOWN;
}

const IrCode* findByName(const char* name) {
  for (size_t i = 0; i < kCodeCount; i++) {
    if (strcmp(kCodes[i].name, name) == 0) {
      return &kCodes[i];
    }
  }
  return nullptr;
}

void printCodeList() {
  Serial.println("---- 信号の一覧 ----");
  for (size_t i = 0; i < kCodeCount && i < 9; i++) {
    const IrCode& code = kCodes[i];
    if (code.raw != nullptr) {
      Serial.printf("  %u：%s（生の信号、%u 個）\n", (unsigned)(i + 1), code.name, code.rawLength);
    } else if (code.type != decode_type_t::UNKNOWN) {
      Serial.printf("  %u：%s（%s 0x%s、%u ビット）\n", (unsigned)(i + 1), code.name,
                    typeToString(code.type).c_str(), uint64ToString(code.value, 16).c_str(), code.bits);
    } else {
      Serial.printf("  %u：%s（未設定。main.cpp の kCodes に値を書く）\n", (unsigned)(i + 1), code.name);
    }
  }
  Serial.printf("  g：%s → %s を %lu ミリ秒あけて送る（+ - で間隔を変える）\n", kSequenceFirst, kSequenceSecond,
                (unsigned long)gapMs);
  Serial.println("  l：この一覧を表示する");
  Serial.println();
}

// 信号を1つ送る。送れたら true
bool sendCode(const IrCode& code) {
  if (!isSet(code)) {
    Serial.printf("「%s」は未設定なので送りません。main.cpp の kCodes に値を書いてください。\n", code.name);
    return false;
  }

  bool ok = true;
  if (code.raw != nullptr) {
    irsend.sendRaw(code.raw, code.rawLength, kRawFrequencyKHz);
  } else {
    ok = irsend.send(code.type, code.value, code.bits, kSendRepeat);
  }
  lastSendEndMs = millis();
  hasSent = true;

  if (ok) {
    Serial.printf("送信：%s（起動から %lu ミリ秒）\n", code.name, (unsigned long)lastSendEndMs);
  } else {
    Serial.printf("送れませんでした：%s の規格（%s）は値では送れません。生の信号（rawData）で送ってください。\n",
                  code.name, typeToString(code.type).c_str());
  }
  return ok;
}

void sendSequence() {
  const IrCode* first = findByName(kSequenceFirst);
  const IrCode* second = findByName(kSequenceSecond);
  if (first == nullptr || second == nullptr) {
    Serial.println("kCodes に「点灯」と「全灯」の行がありません。");
    return;
  }
  Serial.printf("続けて送る：%s → （%lu ミリ秒）→ %s\n", first->name, (unsigned long)gapMs, second->name);
  if (!sendCode(*first)) {
    return;
  }
  delay(gapMs);
  sendCode(*second);
}

void handleKey(char key) {
  if (key >= '1' && key <= '9') {
    const size_t index = key - '1';
    if (index < kCodeCount) {
      sendCode(kCodes[index]);
    } else {
      Serial.printf("%c 番の信号はありません。\n", key);
    }
  } else if (key == 'g') {
    sendSequence();
  } else if (key == '+') {
    gapMs += 100;
    Serial.printf("間隔：%lu ミリ秒\n", (unsigned long)gapMs);
  } else if (key == '-') {
    gapMs = (gapMs >= 100) ? gapMs - 100 : 0;
    Serial.printf("間隔：%lu ミリ秒\n", (unsigned long)gapMs);
  } else if (key == 'l') {
    printCodeList();
  }
  // Enter（\r や \n）など、ほかのキーは無視する
}

// 受信モジュールが拾った信号を表示する。送った直後なら、自分の信号を拾った可能性が高い
void reportReceived() {
  const uint32_t now = millis();
  Serial.printf("受信：%s 0x%s（%u ビット）", typeToString(results.decode_type).c_str(),
                uint64ToString(results.value, 16).c_str(), results.bits);
  if (hasSent && now - lastSendEndMs <= kEchoWindowMs) {
    Serial.printf(" ← 送り終わってから %lu ミリ秒後。自分の信号を拾った可能性が高い\n",
                  (unsigned long)(now - lastSendEndMs));
  } else {
    Serial.println("（元のリモコンなど、ほかからの信号）");
  }
}

void setup() {
  irsend.begin();  // 送信ピンを出力にして LOW（LED消灯）にする

  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== 確認用 4：赤外線送信 ===");
  Serial.printf("送信ピン：GPIO%u　受信ピン：GPIO%u　IRremoteESP8266 v%s\n", config::kIrLedPin, config::kRecvPin,
                _IRREMOTEESP8266_VERSION_STR);
  Serial.println("数字キーを押すと、その信号を送ります。");
  Serial.println();
  printCodeList();

  irrecv.setUnknownThreshold(kMinUnknownSize);
  irrecv.enableIRIn();  // 自分の信号を拾うかを確かめるため、受信も動かしておく
}

void loop() {
  while (Serial.available() > 0) {
    handleKey(static_cast<char>(Serial.read()));
  }

  if (irrecv.decode(&results)) {
    reportReceived();
  }
}
