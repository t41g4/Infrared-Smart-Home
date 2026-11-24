// 開発環境の確認用プログラム（06b）
// ビルドと書き込みができること、シリアルモニタに文字が出ることを確かめる。
// 確認が終わったら、本番のプログラムに置き換える。
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== Infrared Smart Home: 開発環境の確認 ===");
  Serial.printf("ESP32 Arduino core: %d.%d.%d\n",
                ESP_ARDUINO_VERSION_MAJOR, ESP_ARDUINO_VERSION_MINOR, ESP_ARDUINO_VERSION_PATCH);
  Serial.printf("ESP-IDF: %s\n", esp_get_idf_version());
  Serial.printf("チップ: %s rev%d, CPU %d MHz, フラッシュ %u MB\n",
                ESP.getChipModel(), ESP.getChipRevision(), ESP.getCpuFreqMHz(),
                ESP.getFlashChipSize() / (1024 * 1024));
}

void loop() {
  static uint32_t count = 0;
  Serial.printf("動作中 %lu 秒\n", (unsigned long)count++);
  delay(1000);
}
