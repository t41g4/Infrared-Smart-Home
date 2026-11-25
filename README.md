# Infrared Smart Home — ESP32で作る赤外線スマートリモコン

日本語 | [English](README.en.md)

> ESP32で自作した赤外線リモコンをAlexaと連携させ、照明とエアコンを声で操作し、照明は人感センサーで自動で点灯・消灯する。

## 概要

市販のスマートリモコン（SwitchBotなど）に相当する赤外線送信デバイスを、ESP32で自作するプロジェクトです。今ある家電を買い替えずに、Amazon Alexaへの声で操作できるようにします。さらに、人感センサーと照度センサーを使って、部屋の照明を自動で点灯・消灯します。

## 現在の状態

**MVP開発中**（2026年11月時点）

- 書類：要件、構成、部品の選定、回路、開発環境、動作仕様まで作成済み
- 実機：部品は購入済み。開発環境でのビルドとESP32への書き込みを確認し、これから組み立てに入る

進み具合の詳細は [TODO.md](TODO.md) を参照してください。

## このプロジェクトのポイント

- **今ある家電をそのまま使う**：赤外線で操作するので、家電側の改造や買い替えがいらない
- **声で操作する**：Alexa と Sinric Pro を使い、「照明つけて」「エアコンを25度にして」などで操作する
- **部屋の状況に合わせた自動制御**：在室と明るさを見て照明を点け、不在が続けば消す。寝ている間に人感センサーが人を見失っても夜中に点かないよう、手動で消した夜は自動点灯を止める
- **設計の過程を書類で残す**：要件 → 構成 → 設計判断の記録（ADR）→ 動作仕様（状態遷移図）の順に、何をなぜ決めたかを記録している
- **セキュリティを設計段階から考える**：秘密情報をGitに入れない仕組み、在室情報を外部に送らない判断、脅威と対策の一覧を用意している

## システム構成

```mermaid
flowchart LR
  voice(["声"]) --> alexa["Amazon Echo<br/>Alexa"]
  alexa --> sinric["Sinric Pro<br/>（クラウド）"]
  sinric -- Wi-Fi --> esp["ESP32<br/>自作デバイス"]
  sensor["人感センサー<br/>照度センサー"] --> esp
  esp -- 赤外線 --> home["照明・エアコン"]
```

通信方式や部品のつながりの詳細は [docs/architecture.md](docs/architecture.md) を参照してください。

## 使用技術

| 分類 | 使っているもの |
|---|---|
| マイコン | ESP32-DevKitC-32E（ESP32-WROOM-32E） |
| 言語・フレームワーク | C++、ESP32 Arduino core 3.3.13 |
| 開発環境 | VS Code ＋ pioarduino（PlatformIOの派生版） |
| ライブラリ | IRremoteESP8266、SinricPro、BH1750 |
| センサー | LD2410C（24GHzミリ波レーダー）、BH1750（照度） |
| 音声連携 | Amazon Alexa ＋ Sinric Pro |
| 時刻 | NTP |

## できること（MVP）

*作成中：MVPが完成したら、実際の動作に合わせて更新します。*

- **声で操作する**：照明（つける・消す・常夜灯・全灯）、エアコン
- **照明を自動で点ける**：部屋に入ったときに暗ければ点ける（0〜7時は常夜灯で点ける）
- **照明を自動で消す**：不在が10分続いたら消す
- **夜の動き**：0時に点いていたら一度だけ常夜灯にする。7時に在室していれば点ける

動作の決まりの詳細は [docs/behavior.md](docs/behavior.md) を参照してください。

## 必要なもの

| 種類 | 内容 | 詳細 |
|---|---|---|
| ハードウェア | ESP32開発ボード、赤外線LED・受信モジュール、人感センサー、照度センサーなど（部品代 約2,200円） | [docs/bom.md](docs/bom.md) |
| ソフトウェア | VS Code、pioarduino、Python 3 | [docs/development.md](docs/development.md) |
| アカウント・機器 | Amazonアカウント、Amazon Echo、Sinric Proアカウント | — |

## セットアップ

*作成中：MVPが完成したら、実際にゼロからやり直して手順を確かめたうえで書きます。*

1. 開発環境を用意する（[docs/development.md](docs/development.md)）
2. `include/secrets.h.example` をコピーして `include/secrets.h` を作り、Wi-Fi と Sinric Pro の値を入れる
3. 回路を組む（[docs/circuit.md](docs/circuit.md)、[docs/pins.md](docs/pins.md)）
4. ビルドしてESP32に書き込む
5. Sinric Pro と Alexa を設定する

## 使い方

*作成中*

## 書類の一覧

| 書類 | 内容 |
|---|---|
| [docs/requirements.md](docs/requirements.md) | 要件：目的、MVPでやること・やらないこと、完成の条件 |
| [docs/architecture.md](docs/architecture.md) | 構成図と通信方式 |
| [docs/decisions.md](docs/decisions.md) | 設計判断の記録（ADR）：Alexaとの連携方式、センサーの選定、開発環境など |
| [docs/behavior.md](docs/behavior.md) | 照明の動作仕様：状態遷移図、自動と手動の動き |
| [docs/security.md](docs/security.md) | セキュリティ設計：リスクと対策の一覧 |
| [docs/bom.md](docs/bom.md) | 部品表：型番、価格、選定理由 |
| [docs/circuit.md](docs/circuit.md) | 回路図・配線図 |
| [docs/pins.md](docs/pins.md) | ESP32のピンの割り当て |
| [docs/development.md](docs/development.md) | 開発環境の作り方と、動作を確認したバージョン |
| [docs/test-checklist.md](docs/test-checklist.md) | 動作確認チェックリスト：部品ごとの確認の順番、合格条件、記録 |
| [docs/troubleshooting.md](docs/troubleshooting.md) | ハマりログ：詰まったことと解決方法 |
| [TODO.md](TODO.md) | 書類と作業の進み具合 |

## 既知の制限

- 壁のスイッチで照明の電源を切っている間は、赤外線を送っても照明は点かない
- 常夜灯から通常の明るさに戻すと、照明の色と明るさが中間になる

詳しくは [docs/behavior.md](docs/behavior.md) の「既知の制限」を参照してください。

## セキュリティ

- Wi-Fi のパスワードや Sinric Pro の鍵は `include/secrets.h` に書き、`.gitignore` でGitから除外しています。リポジトリには、値を空にした見本（`include/secrets.h.example`）だけを置いています。
- 人感センサーの在室情報は、外部のサービスに送らず、ESP32の中だけで使います。

リスクと対策の一覧は [docs/security.md](docs/security.md) を参照してください。

## ライセンス

未定（公開するときに決めます）
