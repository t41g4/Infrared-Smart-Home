// 確認用プログラム 5：照度センサー BH1750（GY-30）（Issue #6）
// 環境：check_bh1750　手順と合格条件：docs/test-checklist.md
//
// 1. 起動したら I2C のバスを調べて、つながっている機器のアドレスを表示する（BH1750 は 0x23 のはず）
// 2. 0x23 が見つかったら、1秒ごとに明るさ（ルクス）を表示する
//
// キー操作（シリアルモニタで押す。Enter は不要）：
//   r … 最小・最大の記録をリセットする（照明を点けたとき、消したときなど、場面を変えるときに押す）
#include <Arduino.h>
#include <BH1750.h>
#include <Wire.h>

#include "config.h"

constexpr uint8_t kBh1750Address = 0x23;  // ADO をつながないときのアドレス
constexpr uint32_t kIntervalMs = 1000;    // 表示する間隔

BH1750 lightMeter(kBh1750Address);
bool sensorReady = false;
float minLux = 0;
float maxLux = 0;
bool hasRecord = false;

// I2C のバスを調べて、見つかったアドレスを表示する。0x23 が見つかれば true
bool scanI2c() {
  Serial.println("I2C のバスを調べています…");
  int found = 0;
  bool foundBh1750 = false;
  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  見つかった：0x%02X\n", address);
      found++;
      if (address == kBh1750Address) {
        foundBh1750 = true;
      }
    }
  }

  if (found == 0) {
    Serial.println("  何も見つかりませんでした。");
  }
  if (!foundBh1750) {
    Serial.println();
    Serial.println("BH1750（0x23）が見つかりません。次を確かめてください：");
    Serial.println("  - VCC が 3.3V のレールに、GND が GND のレールにつながっているか");
    Serial.printf("  - SDA が GPIO%u、SCL が GPIO%u につながっているか（入れ替わっていないか）\n", config::kI2cSda,
                  config::kI2cScl);
    Serial.println("  - ピンヘッダーのはんだ付けが、となりのピンとつながっていないか、浮いていないか");
    Serial.println("  - 0x5C が見つかったなら、ADO が 3.3V につながっている（ADO はつながない）");
  }
  return foundBh1750;
}

void resetRecord() {
  hasRecord = false;
  Serial.println("最小・最大の記録をリセットしました。");
}

void setup() {
  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== 確認用 5：照度センサー BH1750 ===");
  Serial.printf("SDA：GPIO%u　SCL：GPIO%u\n", config::kI2cSda, config::kI2cScl);

  Wire.begin(config::kI2cSda, config::kI2cScl);
  if (!scanI2c()) {
    return;  // 見つからなければ測らない。配線を直して ENボタン（リセット）を押す
  }

  sensorReady = lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, kBh1750Address, &Wire);
  if (!sensorReady) {
    Serial.println("BH1750 の初期化に失敗しました。配線を確かめて ENボタン（リセット）を押してください。");
    return;
  }
  Serial.println();
  Serial.printf("1秒ごとに明るさを表示します。「暗い」の判定は %.0f ルクス以下（config.h の kDarkLux）。\n",
                config::kDarkLux);
  Serial.println("センサーを手で覆うと値が下がり、ライトを近づけると上がるはずです。r で最小・最大をリセット。");
  Serial.println();
}

void loop() {
  while (Serial.available() > 0) {
    if (Serial.read() == 'r') {
      resetRecord();
    }
  }

  static uint32_t lastMs = 0;
  if (!sensorReady || millis() - lastMs < kIntervalMs) {
    return;
  }
  lastMs = millis();

  const float lux = lightMeter.readLightLevel();
  if (lux < 0) {
    Serial.printf("読み取りに失敗しました（%.0f）。配線を確かめてください。\n", lux);
    return;
  }

  if (!hasRecord) {
    minLux = maxLux = lux;
    hasRecord = true;
  }
  minLux = min(minLux, lux);
  maxLux = max(maxLux, lux);

  Serial.printf("明るさ %8.1f ルクス  %s　（最小 %.1f／最大 %.1f）\n", lux,
                lux <= config::kDarkLux ? "暗い" : "明るい", minLux, maxLux);
}
