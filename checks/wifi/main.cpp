// 確認用プログラム 7：Wi-Fi と時刻（NTP）（Issue #7）
// 環境：check_wifi　手順と合格条件：docs/test-checklist.md
//
// include/secrets.h の Wi-Fi に接続し、NTP サーバーから日本時間を取る。
// そのあと10秒ごとに、接続の状態・電波の強さ・時刻を表示する。
// Wi-Fi のパスワードは表示しない。
//
// secrets.h がまだなければ、include/secrets.h.example をコピーして作る（docs/development.md の手順6）。
// この確認では Sinric Pro の値は使わないので、空のままでよい（platformio.ini の SECRETS_WIFI_ONLY）。
#include <Arduino.h>
#include <WiFi.h>
#include <time.h>

#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "include/secrets.h がありません。include/secrets.h.example をコピーして作ってください（docs/development.md の手順6）"
#endif

constexpr uint32_t kConnectTimeoutMs = 20 * 1000;  // 接続を待つ時間
constexpr uint32_t kNtpTimeoutMs = 10 * 1000;      // 時刻が取れるのを待つ時間
constexpr uint32_t kStatusIntervalMs = 10 * 1000;  // 状態を表示する間隔

uint32_t disconnectCount = 0;
bool wasConnected = false;

const char* statusText(wl_status_t status) {
  switch (status) {
    case WL_CONNECTED:
      return "接続中";
    case WL_NO_SSID_AVAIL:
      return "SSID が見つからない（名前の間違い、5GHz帯のSSID、電波が届かない）";
    case WL_CONNECT_FAILED:
      return "接続に失敗（パスワードの間違いなど）";
    case WL_CONNECTION_LOST:
      return "接続が切れた";
    case WL_DISCONNECTED:
      return "切断中";
    case WL_IDLE_STATUS:
      return "待機中";
    default:
      return "そのほか";
  }
}

// 電波の強さの目安
const char* rssiText(int rssi) {
  if (rssi >= -60) return "強い";
  if (rssi >= -70) return "ふつう";
  if (rssi >= -80) return "弱い（切れやすい）";
  return "とても弱い";
}

void printTime() {
  struct tm now;
  if (getLocalTime(&now, 0)) {
    Serial.printf("日本時間：%04d-%02d-%02d %02d:%02d:%02d\n", now.tm_year + 1900, now.tm_mon + 1, now.tm_mday,
                  now.tm_hour, now.tm_min, now.tm_sec);
  } else {
    Serial.println("日本時間：まだ取れていない");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);  // シリアルモニタの接続を待つ
  Serial.println();
  Serial.println("=== 確認用 7：Wi-Fi と時刻 ===");
  Serial.println("secrets.h の WIFI_SSID に接続します…");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const uint32_t startMs = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startMs < kConnectTimeoutMs) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.printf("接続できませんでした：%s\n", statusText(WiFi.status()));
    Serial.println("ESP32 は 2.4GHz帯だけに対応しています。secrets.h の値を確かめて、ENボタン（リセット）を押してください。");
    return;
  }

  wasConnected = true;
  Serial.printf("接続しました（%lu ミリ秒）　IPアドレス：%s　電波：%d dBm（%s）　チャンネル：%d\n",
                (unsigned long)(millis() - startMs), WiFi.localIP().toString().c_str(), WiFi.RSSI(),
                rssiText(WiFi.RSSI()), WiFi.channel());

  // 時刻：config.h の NTP サーバーと時間帯（日本時間）を使う
  Serial.printf("時刻を取っています（%s、予備 %s）…\n", config::kNtpServer1, config::kNtpServer2);
  configTzTime(config::kTimeZone, config::kNtpServer1, config::kNtpServer2);
  struct tm now;
  if (getLocalTime(&now, kNtpTimeoutMs)) {
    printTime();
  } else {
    Serial.println("時刻が取れませんでした。インターネットにつながっているか確かめてください。");
  }
  Serial.println();
}

void loop() {
  static uint32_t lastMs = 0;
  if (millis() - lastMs < kStatusIntervalMs) {
    return;
  }
  lastMs = millis();

  const wl_status_t status = WiFi.status();
  const bool connected = status == WL_CONNECTED;
  if (wasConnected && !connected) {
    disconnectCount++;
  }
  wasConnected = connected;

  if (connected) {
    Serial.printf("[%s] 電波 %d dBm（%s）　切れた回数 %lu　", statusText(status), WiFi.RSSI(), rssiText(WiFi.RSSI()),
                  (unsigned long)disconnectCount);
  } else {
    Serial.printf("[%s] 切れた回数 %lu　", statusText(status), (unsigned long)disconnectCount);
  }
  printTime();
}
