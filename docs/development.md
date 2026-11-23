# 開発環境

ファームウェア（ESP32のプログラム）を書いて書き込むための環境。開発環境を選んだ理由は [decisions.md](decisions.md) ADR-005を参照。

**目的**：PCを替えたときや半年後に、同じ環境を作り直して同じようにビルドできるようにする。

## 構成の要点

| 項目 | 内容 |
|---|---|
| エディタ | VS Code |
| 開発環境 | **pioarduino**（PlatformIOの派生版。VS Codeの拡張機能） |
| フレームワーク | Arduino（ESP32 Arduino core 3.x） |
| ボード | ESP32-DevKitC-32E → PlatformIOのボード名は `esp32dev` |
| シリアルモニタ | 115200bps |

公式のPlatformIOではなくpioarduinoを使うのは、SinricProがESP32 Arduino core 3.xを必要とし、公式のPlatformIOのESP32用プラットフォームがcore 3.xに対応していないため（ADR-005）。

## インストール手順

まだPCに入っていないので、入れたらこの手順を実際の内容に合わせて直す。

1. **VS Codeを入れる**：code.visualstudio.com から。
2. **Python 3を入れる**：python.org から。Windowsではインストール画面の「Add Python to PATH」に必ずチェックを入れる。
3. **pioarduinoの拡張機能を入れる**：VS Codeの拡張機能（Ctrl+Shift+X）で「pioarduino」を検索してインストールする。確認が出たら発行元を信頼し、Core CLIのインストールにも同意する。アイコンが出なければVS Codeを再起動する。
   - **公式の「PlatformIO IDE」拡張機能とは同時に入れない**。両方入れると競合する。
4. **USBドライバを確認する**：ボードをUSBでつなぎ、PCがシリアルポートとして認識するか確かめる。
   - DevKitC-32EのUSB変換チップは、版によってCP2102N（CP210x）またはCH9102。USB端子の近くのチップの刻印を見て、認識しなければそのドライバを入れる。
   - 認識しないときは、ケーブルが充電専用でないかも疑う。
5. **リポジトリをクローンしてVS Codeで開く**：pioarduinoが`platformio.ini`を読み込み、プラットフォームとライブラリを自動でダウンロードする（初回は時間がかかる）。
6. **`include/secrets.h` を作る**：`include/secrets.h.example`をコピーして値を入れる（[../include/secrets.h.example](../include/secrets.h.example)）。

## フォルダ構成

リポジトリの一番上を、そのままPlatformIOのプロジェクトにする。

```
Infrared-Smart-Home/
├── platformio.ini        … ビルド設定（プラットフォーム、ボード、ライブラリのバージョン）
├── src/
│   └── main.cpp          … プログラム本体
├── include/
│   ├── secrets.h         … 本物の秘密情報（Gitに入れない）
│   ├── secrets.h.example … 秘密情報の見本（Gitに入れる）
│   └── config.h          … 秘密ではない設定：照度のしきい値、不在判定の時間など（Gitに入れる、作成予定）
├── lib/                  … 自作のライブラリを置く場所（必要になったら）
├── docs/                 … 書類
└── .pio/                 … ビルド結果とダウンロードしたライブラリ（Gitに入れない）
```

## platformio.ini（予定）

コードを書き始めるときに、この内容で作る。

```ini
[env:esp32dev]
; pioarduino のESP32用プラットフォーム（ESP32 Arduino core 3.x）
; 最初は stable を使い、動作を確認できたら、そのときのバージョン番号入りのURLに書き換えて固定する
platform = https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip
board = esp32dev
framework = arduino

monitor_speed = 115200
monitor_filters = esp32_exception_decoder   ; 異常終了したとき、どこで止まったかを表示する
upload_speed = 921600                       ; 書き込みに失敗するときは 115200 に下げる

lib_deps =
    crankyoldgit/IRremoteESP8266 @ ^2.9.0   ; 2.9.0 から ESP32 core 3.x に対応
    sinricpro/SinricPro                     ; 初回ビルドで入ったバージョンを確認して固定する
    claws/BH1750 @ ^1.3.0
    ; LD2410C を UART で使うときに追加：ncmreynolds/ld2410
```

- `lib_deps` に書いたライブラリは、ビルド時に自動でダウンロードされる。手で入れる必要はない。
- SinricProに必要なArduinoJsonとWebSocketsは、SinricProと一緒に自動で入る。
- `^2.9.0` は「2.9.0以上、3.0.0未満」という意味。大きな変更（メジャーバージョンの更新）が勝手に入るのを防ぐ。

## よく使う操作

VS Codeの画面下のバー、またはpioarduinoのサイドバーから操作する。

| 操作 | ボタン | コマンド（ターミナル） |
|---|---|---|
| ビルド | ✓ | `pio run` |
| 書き込み | → | `pio run -t upload` |
| シリアルモニタ | コンセントの絵 | `pio device monitor` |
| 使っているライブラリとバージョンの一覧 | — | `pio pkg list` |

## 書き込みできないとき

1. シリアルモニタを開いたままだとポートが使えないので、閉じてから書き込む。
2. 「Connecting...」で止まったら、ボードの **BOOTボタンを押したまま** にして、書き込みが始まったら離す。
3. `upload_speed` を `115200` に下げる。
4. USBケーブルをデータ通信対応のものに替える。ドライバを確認する。

解決したら、原因と対処を `docs/troubleshooting.md`（ハマりログ）に書く。

## 動作を確認したバージョンの記録

ビルドと書き込みが成功したら、ここに1行追加する。ライブラリを更新したときも同じように追加する。バージョンは `pio pkg list` で確認できる。

| 日付 | PCのOS | pioarduinoプラットフォーム | ESP32 Arduino core | IRremoteESP8266 | SinricPro | BH1750 | 確認した内容 |
|---|---|---|---|---|---|---|---|
| | | | | | | | |
