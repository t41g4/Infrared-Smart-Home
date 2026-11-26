# 開発環境

ファームウェア（ESP32のプログラム）を書いて書き込むための環境。開発環境を選んだ理由は [decisions.md](decisions.md) ADR-005を参照。

**目的**：PCを替えたときや半年後に、同じ環境を作り直して同じようにビルドできるようにする。

## 構成の要点

| 項目 | 内容 |
|---|---|
| エディタ | VS Code |
| 開発環境 | **pioarduino**（PlatformIOの派生版。VS Codeの拡張機能） |
| フレームワーク | Arduino（ESP32 Arduino core **3.3.13**。pioarduinoプラットフォーム 55.03.313 に固定） |
| ボード | ESP32-DevKitC-32E → PlatformIOのボード名は `esp32dev` |
| シリアルモニタ | 115200bps |

公式のPlatformIOではなくpioarduinoを使うのは、SinricProがESP32 Arduino core 3.xを必要とし、公式のPlatformIOのESP32用プラットフォームがcore 3.xに対応していないため（ADR-005）。

## インストール手順

2026-11-24に Windows 11 で1〜3と5を実施し、ビルドまで確認した。4（USBドライバ）は書き込みのときに確認する。

1. **VS Codeを入れる**：code.visualstudio.com から。✓ 導入済み
2. **Python 3を入れる**：python.org から。Windowsではインストール画面の「Add Python to PATH」に必ずチェックを入れる。✓ Python 3.13.4 導入済み
3. **pioarduinoの拡張機能を入れる**：VS Codeの拡張機能（Ctrl+Shift+X）で「pioarduino」を検索し、**「pioarduino IDE」（発行元：pioarduino、ID：`pioarduino.pioarduino-ide`）** をインストールする。確認が出たら発行元を信頼し、Core CLIのインストールにも同意する。✓ 導入済み
   - **入れたあとは、VS Codeを一度閉じて開き直す**。開き直すまで、画面下のバーにビルド（✓）などのボタンが出なかった（[troubleshooting.md](troubleshooting.md) #1）。
   - Marketplaceのページ：https://marketplace.visualstudio.com/items?itemName=pioarduino.pioarduino-ide
   - **公式の「PlatformIO IDE」拡張機能とは同時に入れない**。両方入れると競合する。
   - **C/C++の拡張機能を別に入れる**：pioarduino IDEはコード補完用の拡張機能を自動では入れない。Microsoftの「C/C++」拡張機能（`ms-vscode.cpptools`）を入れる。✓ 導入済み
   - リポジトリの `.vscode/extensions.json` には、pioarduinoが自動で書いた「推奨する拡張機能」の一覧が入っている。別のPCでこのフォルダを開くと、VS Codeが入れるように勧めてくる。
4. **USBドライバを確認する**：ボードをUSBでつなぎ、PCがシリアルポートとして認識するか確かめる。
   - DevKitC-32EのUSB変換チップは、版によってCP2102N（CP210x）またはCH9102。USB端子の近くのチップの刻印を見て、認識しなければそのドライバを入れる。
   - 認識しないときは、ケーブルが充電専用でないかも疑う。
5. **リポジトリをクローンしてVS Codeで開く**：`platformio.ini`がある階層のフォルダを開く。pioarduinoが`platformio.ini`を読み込み、プラットフォームとライブラリを自動でダウンロードする（初回は時間がかかる）。ダウンロードしたものは、ユーザーフォルダの `.platformio` に保存される。✓ 実施済み
   - 「このフォルダの作成者を信頼しますか」と聞かれたら「信頼する」を選ぶ。信頼しないと制限モードになり、拡張機能が動かない。
   - **Gitのメールアドレスを非公開用にする**：コミットには作者のメールアドレスが記録される。GitHubの Settings → Emails で「Keep my email addresses private」を有効にし、表示される `…@users.noreply.github.com` を `git config --global user.email` に設定する（[security.md](security.md)）。
6. **`include/secrets.h` を作る**：`include/secrets.h.example`をコピーして値を入れる（[../include/secrets.h.example](../include/secrets.h.example)）。
   - Wi-Fiの確認用プログラム（`check_wifi`）だけを動かすときは、Wi-Fiの2行を埋めればよい。Sinric Proの値が空でもビルドできる（`platformio.ini` の `SECRETS_WIFI_ONLY`）。

## フォルダ構成

リポジトリの一番上を、そのままPlatformIOのプロジェクトにする。

```
Infrared-Smart-Home/
├── platformio.ini        … ビルド設定（プラットフォーム、ボード、ライブラリのバージョン）
├── src/
│   └── main.cpp          … プログラム本体
├── checks/               … 部品ごとの確認用プログラム（下の「部品ごとの確認用プログラム」）
│   ├── power/main.cpp    … 電源レールの電圧（テスターがないとき）
│   ├── ir_recv/main.cpp  … 赤外線受信
│   ├── ir_blink/main.cpp … 赤外線LEDの点滅
│   ├── ir_send/main.cpp  … 赤外線送信
│   ├── bh1750/main.cpp   … 照度センサー
│   ├── ld2410c/main.cpp  … 人感センサー
│   └── wifi/main.cpp     … Wi-Fiと時刻
├── include/
│   ├── secrets.h         … 本物の秘密情報（Gitに入れない）
│   ├── secrets.h.example … 秘密情報の見本（Gitに入れる）
│   └── config.h          … 秘密ではない設定：ピン番号、照度のしきい値、不在判定の時間など（Gitに入れる）
├── lib/                  … 自作のライブラリを置く場所（必要になったら）
├── docs/                 … 書類
└── .pio/                 … ビルド結果とダウンロードしたライブラリ（Gitに入れない）
```

## platformio.ini

リポジトリの [platformio.ini](../platformio.ini) が正本。主な内容は次のとおり。

```ini
[platformio]
default_envs = esp32dev          ; ✓ や → で環境を選んでいないときに使う環境

[env]                            ; すべての環境に共通する設定
; pioarduino のESP32用プラットフォーム 55.03.313（ESP32 Arduino core 3.3.13）に固定
platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.313/platform-espressif32.zip
board = esp32dev
framework = arduino

monitor_speed = 115200
monitor_filters = esp32_exception_decoder   ; 異常終了したとき、どこで止まったかを表示する
upload_speed = 921600                       ; 書き込みに失敗するときは 115200 に下げる

[env:esp32dev]                   ; 本番のプログラム（src/）
; ライブラリは、使うコードを書くときに先頭の ; を外して有効にする
lib_deps =
;    crankyoldgit/IRremoteESP8266 @ ^2.9.0   ; 2.9.0 から ESP32 core 3.x に対応
;    sinricpro/SinricPro                     ; 初回ビルドで入ったバージョンを確認して固定する
;    claws/BH1750 @ ^1.3.0
;    ncmreynolds/ld2410                      ; LD2410C を UART で使うときに追加

[env:check_ir_recv]              ; 確認用プログラムの環境（ほかの check_○○ も同じ形）
build_src_filter = +<../checks/ir_recv/>
lib_deps = crankyoldgit/IRremoteESP8266 @ ^2.9.0
```

- **プラットフォームを固定している理由**：URLの `stable` は「その時点の最新版」を指すので、ある日突然中身が変わる。実際に `stable` は2026-11-19に ESP32 Arduino core **4.0.0**（61.04.00）へ切り替わった。SinricProとIRremoteESP8266がcore 4で動くかはまだ確認できていないため、core 3系の最新版（55.03.313、2026-11-17公開）に固定している。
- 本番の `esp32dev` では、ライブラリはまだすべて無効にしてある。環境そのものに問題がないことを先に確かめるため。確認用プログラムの環境では、それぞれ必要なライブラリだけを有効にしている。

- `lib_deps` に書いたライブラリは、ビルド時に自動でダウンロードされる。手で入れる必要はない。
- SinricProに必要なArduinoJsonとWebSocketsは、SinricProと一緒に自動で入る。
- `^2.9.0` は「2.9.0以上、3.0.0未満」という意味。大きな変更（メジャーバージョンの更新）が勝手に入るのを防ぐ。

## 部品ごとの確認用プログラム（checks/）

部品を1つずつつないで確かめるための小さなプログラム。本番のプログラム（`src/main.cpp`）を書き換えずに済むよう、`checks/` に部品ごとのフォルダを分けて置いている。手順と合格条件は [test-checklist.md](test-checklist.md)。

**しくみ**

- `platformio.ini` の `[env:○○]` の1つ1つを「環境」と呼ぶ。環境は「どのコードを、どのライブラリと一緒にビルドするか」の組み合わせ。
- 本番の `esp32dev` は `src/` をビルドする。確認用の `check_○○` は、`build_src_filter` で `src/` のかわりに `checks/○○/` だけをビルドする。
- 共通の設定（プラットフォーム、ボード、シリアルモニタの速さなど）は `[env]` に1回だけ書き、各環境が引き継ぐ。
- `include/`（`config.h`、`secrets.h`）はすべての環境から使える。ピン番号は確認用プログラムも `config.h` の定数を使うので、ピンを変えたときに直すのは1か所で済む。
- ESP32に入るプログラムは常に1つだけ。`check_ir_recv` を書き込めば受信の確認用プログラムに、`esp32dev` を書き込めば本番のプログラムに置き換わる。

**動かし方**

- VS Code：pioarduinoのサイドバーの「PROJECT TASKS」で環境の名前を開き、「Upload and Monitor」を押す。または、画面下のバーにある環境の表示（`Default` や `env:esp32dev`）をクリックして環境を選んでから、✓ や → を押す。
- ターミナル：`pio run -e check_ir_recv -t upload -t monitor`（`-e` のあとに環境の名前）
- `default_envs = esp32dev` にしてあるので、環境を選ばずに ✓ を押したときは本番のプログラムだけがビルドされる。

**確認用プログラムを足すとき**

1. `checks/` に新しいフォルダを作り、`main.cpp` を置く。
2. `platformio.ini` に `[env:check_○○]` を足し、`build_src_filter = +<../checks/○○/>` と、必要なら `lib_deps` を書く。ライブラリのバージョン指定は本番の `esp32dev` と揃える。
3. [test-checklist.md](test-checklist.md) の表に足す。

## 初回の動作確認（06b）

リポジトリの [src/main.cpp](../src/main.cpp) は、開発環境を確かめるだけのプログラム。ライブラリも `secrets.h` も使わない。

1. VS Codeでリポジトリのフォルダを開く。初回はプラットフォームとツールのダウンロードに時間がかかる（数百MB）。
2. ビルド（✓）が `SUCCESS` で終わることを確かめる。
3. ボードをUSBでつなぎ、書き込み（→）をする。
4. シリアルモニタを開き、次のような表示が出れば成功。
   - 書き込みのあとにシリアルモニタを開くと、起動直後の数行はもう流れてしまっていて、「動作中 ○ 秒」から表示される。最初から見たいときは、ボードの **ENボタン**（リセット）を1回押す。
   - 開いたときに出る `Esp32ExceptionDecoder: ROM ELF found…` と `Please build project in debug configuration…` は、異常終了したときの解析機能（`monitor_filters`）の準備ができたという案内で、エラーではない。

```
=== Infrared Smart Home: 開発環境の確認 ===
ESP32 Arduino core: 3.3.13
ESP-IDF: v5.5.x
チップ: ESP32-D0WD-V3 rev3, CPU 240 MHz, フラッシュ 4 MB
動作中 0 秒
動作中 1 秒
```

5. 表示されたバージョンと、`pio pkg list` の結果を、下の「動作を確認したバージョンの記録」に書く。

チップ名、リビジョン、ESP-IDFの細かい番号は、ボードの個体やプラットフォームによって変わる。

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
| 2026-11-24 | Windows 11 | 55.03.313 | 3.3.13（ESP-IDF 5.5.0、GCC 14.4.0、esptool 5.6.0） | 未使用 | 未使用 | 未使用 | 確認用プログラムのビルド成功（ESP32 240MHz、320KB RAM、4MB Flash と認識）。2026-11-25 にCOM5へ書き込み、シリアル表示を確認。表示：ESP-IDF v5.5.6-436-ga45de8ccca1、チップ ESP32-D0WD-V3 rev301（v3.1）、CPU 240MHz、フラッシュ 4MB |
