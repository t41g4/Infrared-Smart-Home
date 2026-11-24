# 構成図

MVP（Sinric Pro使用）の構成。決定の理由は [decisions.md](decisions.md) を参照。
点線は、常時ではない通信を表す。

```mermaid
flowchart LR
  user(["ユーザー（声）"])
  phone["スマホ<br/>Alexaアプリ"]
  echo["Amazon Echo"]
  alexa["Alexaクラウド"]
  sinric["Sinric Proクラウド"]
  ntp["NTPサーバー<br/>ntp.nict.jp"]
  router["Wi-Fiルーター"]
  pc["PC<br/>（開発・信号の読み取り）"]
  remote["既存の照明リモコン"]
  power["USB電源アダプタ 5V"]

  subgraph dev["自作デバイス"]
    esp["ESP32-WROOM-32"]
    tx["赤外線LED<br/>＋トランジスタ"]
    rx["赤外線受信モジュール"]
    radar["人感センサー<br/>LD2410C"]
    lux["照度センサー<br/>BH1750"]
  end

  light["照明"]
  ac["エアコン"]

  user -- 音声 --> echo
  echo -- インターネット --> alexa
  phone -- "インターネット（設定・定型アクション）" --> alexa
  alexa -- "Sinric Proスキル" --> sinric
  sinric -- "WebSocket（TLS・HMAC署名）" --> router
  router -- Wi-Fi --> esp
  esp -. "NTP（時刻の取得）" .-> ntp
  power -- USB --> esp
  pc -. "USB（シリアルモニタ）" .-> esp

  esp -- "GPIO（38kHz）" --> tx
  rx -- GPIO入力 --> esp
  radar -- "OUTピン（GPIO）／UART" --> esp
  lux -- I2C --> esp
  remote -. "赤外線（信号の読み取り、普段の操作の受信）" .-> rx

  tx -. "赤外線（読み取った信号）" .-> light
  tx -. "赤外線（メーカー規格で組み立て）" .-> ac
```

## 通信方式

人感センサーの状態は外部（Sinric Pro）には送らない（decisions.md ADR-007）。Sinric Proに登録するのは照明とエアコンの2台。

| 区間 | 方式 |
|---|---|
| ユーザー → Echo | 音声 |
| Echo、スマホ → Alexaクラウド | インターネット |
| Alexaクラウド → Sinric Proクラウド | Sinric Proスキル（アカウントリンク） |
| Sinric Proクラウド → ESP32 | WebSocket。ESP32から接続して常時待ち受ける。TLSで暗号化し、命令にはHMAC署名が付く |
| ESP32 → NTPサーバー | 時刻の取得（UDP）。起動時と1日1回。取れないときは夜間として扱う（decisions.md ADR-008） |
| PC → ESP32 | USB。プログラムの書き込みと、照明リモコンの信号の読み取りに使う |
| ESP32 → 赤外線LED | GPIO出力（38kHzで点滅）。トランジスタで電流を増やす |
| 赤外線受信モジュール → ESP32 | GPIO入力。照明の元のリモコンの操作も常に受け取り、状態の更新に使う（behavior.md） |
| 人感センサー（LD2410C） → ESP32 | 最初はOUTピン（GPIO入力）。詳しく設定するときはUART（256000bps） |
| 照度センサー（BH1750） → ESP32 | I2C（SDA：GPIO21、SCL：GPIO22）。温湿度計を追加するときは同じ線を共有する |
| 赤外線LED → 照明・エアコン | 赤外線 |

## 電源

- USB電源アダプタ（5V）からESP32に給電する。
- LD2410Cは5Vが必要なので、ESP32の5Vピン（VIN）から取る。
- BH1750と赤外線受信モジュールは、ESP32の3.3Vから取る。

## MVPの後の構成（予定）

- スマホのブラウザから使う学習画面を追加する（ESP32がWebページを表示する）。
- Sinric Proクラウドを、AWS（Lambda、IoT Core）に置き換える。
- 温湿度計を追加する（I2C方式なら、BH1750と同じ線につなぐ）。
