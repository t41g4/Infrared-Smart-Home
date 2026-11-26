# 書類TODO

書類を作る順に並べたチェックリスト。書類をプッシュするときに、同じコミットでここにもチェックを付ける。

「開発ログ」と「ハマりログ」は内容が重なるため、ハマりログ1本にまとめている。

## 進み具合

| # | 書類 | パス | 状態 |
|---|---|---|---|
| 01 | 要件メモ | [docs/requirements.md](docs/requirements.md) | 完了 |
| 02 | 構成図 | [docs/architecture.md](docs/architecture.md) | 完了 |
| 03 | 部品表（BOM） | [docs/bom.md](docs/bom.md) | 作成済み（2026-11-16 購入） |
| 04 | 回路図・配線図 | [docs/circuit.md](docs/circuit.md) | 作成済み（組み立て後に配線写真を追加） |
| 05 | ピンアサイン表 | [docs/pins.md](docs/pins.md) | 完了（定数名は include/config.h と一致） |
| 06 | 秘密情報の管理 | [include/secrets.h.example](include/secrets.h.example) | 完了（本物の secrets.h は各自のPCで作る） |
| 06b | 開発環境（後から追加） | [docs/development.md](docs/development.md) | 完了（2026-11-25 ビルド・書き込み・シリアル表示を確認） |
| 06c | 動作仕様＋config.h（後から追加） | [docs/behavior.md](docs/behavior.md)、[include/config.h](include/config.h) | 完了（2026-11-25） |
| 07 | README（骨組み） | [README.md](README.md)、[README.en.md](README.en.md) | 完了（2026-11-25、日本語・英語） |
| 08 | TODO／Issue | [GitHub Issues](https://github.com/t41g4/Infrared-Smart-Home/issues)（#2〜#17、マイルストーン MVP） | 完了（2026-11-25） |
| 09 | ハマりログ | [docs/troubleshooting.md](docs/troubleshooting.md) | 開始済み（以後継続） |
| 09b | 部品ごとの動作確認（後から追加） | [docs/test-checklist.md](docs/test-checklist.md)（前半）、[checks/](checks/) | 作成済み（2026-11-26、順番・合格条件・記録欄と確認用プログラム）。確認中：1. 電源は合格（2026-11-26） ← 次はここ（2. 赤外線受信、Issue #3） |
| 10 | 赤外線コード一覧 | docs/ir-codes.md | 未着手 |
| 10b | 外部サービスの設定記録（後から追加） | docs/cloud-setup.md | 未着手 |
| 11 | 設計判断メモ（ADR） | [docs/decisions.md](docs/decisions.md) | 継続中（ADR-001〜008） |
| 12 | 動作確認チェックリスト（総合確認） | [docs/test-checklist.md](docs/test-checklist.md)（後半） | 未着手 |
| 13 | README（完成） | README.md | 未着手 |
| 14 | 既知の問題・CHANGELOG | CHANGELOG.md | 未着手 |
| 15 | LICENSE | LICENSE | 公開する場合のみ |
| — | セキュリティ設計（簡易版） | [docs/security.md](docs/security.md) | 作成済み（TODOとは別に先行して作成） |

---

## Phase 1 作り始める前

### 01 要件メモ（スコープ）
`docs/requirements.md`　すべての出発点。何を作り、何を作らないかを決める。

- [x] 目的を1〜2文で書く
- [x] やること（MVP）を3〜5個に絞る
- [x] やらないことを書く
- [x] 「どうなったら完成か」を決める

### 02 構成図
`docs/architecture.md`　要件が決まったら、全体のつながりを1枚にする。

- [x] 登場する機器を洗い出す
- [x] 矢印に通信方式を書く
- [x] 電源の取り方を書く
- [x] 図をリポジトリに保存する（Mermaid）

### 03 部品表（BOM）（あると助かる）
`docs/bom.md`　構成図に出てきた部品を、買う前に一覧にする。

- [x] 部品名と型番を書く
- [x] 個数、価格の目安、購入先を書く
- [x] 手持ちの部品と要購入の部品を区別する
- [x] 購入したら、実際の価格と購入日を記入する

## Phase 2 配線・環境づくり

### 04 回路図・配線図
`docs/circuit.md`（図は `docs/circuit/schematic.svg`）　配線しながら書く。組み終わってからでは思い出せない。

- [x] 赤外線LEDの駆動回路を書く（トランジスタ、抵抗値、LED2個の向き）
- [x] 赤外線受信モジュールの接続を書く（3.3V給電）
- [x] LD2410Cの接続を書く（5V給電、OUTピン）
- [x] BH1750の接続を書く（I2C、3.3V給電）
- [ ] 実物の配線写真も撮って残す

### 05 ピンアサイン表
`docs/pins.md`　回路図と同時に作る。コードとの対応表になる。

- [x] GPIO番号と用途を表にする（I2CはSDA：GPIO21、SCL：GPIO22）
- [x] 避けるピンをメモする（GPIO34〜39は入力専用、0/2/12/15は起動時に影響するストラッピングピン）
- [x] コード内のピン定数名と表を一致させる（include/config.h）

### 06 秘密情報の管理（あると助かる）
`include/secrets.h.example`　Wi-Fi接続やSinric Proのコードを書く前に。一度コミットした秘密情報は履歴から消すのが大変。

- [x] Wi-FiのSSIDとパスワード、Sinric ProのApp KeyとApp Secretを別ファイル（secrets.h）に分ける
- [x] secrets.h を .gitignore に追加する
- [x] 値を空にした secrets.h.example をコミットする
- [x] docs/security.md の「認証情報の漏えい」の状態を更新する

### 06b 開発環境（後から追加）
`docs/development.md`　PCを替えたときや半年後に、同じ環境を作り直せるようにする。

- [x] 開発環境を決める（ADR-005：VS Code＋pioarduino）
- [x] docs/development.md を書く（インストール手順、フォルダ構成、platformio.ini の予定、バージョン記録表）
- [x] .gitignore を PlatformIO 用に直す（.pio/ を除外、lib/ の除外を外す）
- [x] PCにVS Code、Python、pioarduinoを入れ、インストール手順を実際の内容に合わせて直す（Windows 11、2026-11-24）
- [x] platformio.ini と確認用プログラム（src/main.cpp）を作る（プラットフォームは 55.03.313＝ESP32 Arduino core 3.3.13 に固定）
- [x] PCで確認用プログラムをビルドする（2026-11-24 成功）
- [x] 書き込みをし、シリアルモニタに文字が出ることを確かめる（2026-11-25、COM5）
- [x] 動いたバージョンを development.md の記録表に書く

### 06c 動作仕様＋config.h（後から追加）
`docs/behavior.md`、`include/config.h`　コードを書く前に、どの状況でどう動くかを決める。06bが終わったら着手する。

- [x] 照明のリモコンのボタンの種類を確認する（点灯・消灯・常夜灯・全灯が別。T1〜T4の試験結果は behavior.md）
- [x] 状態遷移図を書く（Mermaidが正本。最初の案は docs/behavior/original-draft.drawio.png）
- [x] 手動操作（音声・元のリモコン）と自動制御が衝突したときの動きを決める（自動点灯の停止）
- [x] 赤外線が一方通行で、実際の状態とずれることへの対処を決める（状態を直接指定するボタン＋元のリモコンの受信）
- [x] 人感センサーの状態をSinric Proに送るかを決める（送らない：ADR-007）
- [x] しきい値と時間の初期値を include/config.h に書く

### 07 README（骨組み）
`README.md`（日本語）、`README.en.md`（英語）　この時点では見出しだけでいい。中身は最後に埋める。
作品として見せる相手を主な読み手にする。詳しい内容は docs/ に任せ、README は入口として各書類へ案内する。

- [x] 概要を1行で書く
- [x] 見出しを用意する（概要、現在の状態、ポイント、構成、使用技術、できること、必要なもの、セットアップ、使い方、書類の一覧、既知の制限、セキュリティ、ライセンス）
- [x] 英語版を用意する

### 08 TODO／Issue
GitHub Issues　要件メモのMVPを作業単位に分ける。

**役割の分け方**：TODO.md は**書類**を作る順番と進み具合、GitHub Issues は**プログラムと実機**の作業と不具合を管理する。不具合は1件ごとに `bug` のIssueを立て、直したコミットに `Closes #番号` を書いて閉じる。

- [x] MVPの各項目をIssueに分解する（#2〜#17 の16件、マイルストーン「MVP」）
- [x] ラベルを作る（feature / bug / docs）
- [x] GitHub Projects のボードを作る（Item closed・Auto-add を有効）

| Issue | 内容 | 関係するTODO |
|---|---|---|
| #2〜#6 | 実機の準備（回路、リモコンの読み取り、赤外線送信、LD2410C、BH1750） | 04、09b、10 |
| #7〜#13 | プログラム（Wi-Fi・NTP、信号の送信、リモコンの受信、状態管理、自動点灯・消灯、夜間、Sinric Pro、エアコン） | — |
| #14〜#17 | Alexaの設定、総合確認、1週間の連続運用 | 10b、12、13 |

### 09 ハマりログ（ここから継続）
`docs/troubleshooting.md`　ファイルだけ先に作っておき、詰まるたびに書き足す。

- [x] テンプレートを用意する（症状／原因／解決／参考）
- [x] 最初の1件を書く（#1 ボタンが出ない、#2 stable の中身が core 4 に変わっていた）

### 09b 部品ごとの動作確認（後から追加）
`docs/test-checklist.md`（前半：単体確認）　組み立てたあと、部品を1つずつつないで確かめる。全部つないでから動かないと原因を絞り込めない。

- [x] 確認の順番と合格条件を書く（電源 → 赤外線受信 → 赤外線LEDの点滅 → 赤外線送信 → BH1750 → LD2410C → Wi-Fiと時刻 → Sinric Pro。受信を送信より先にして、送信の確認に受信モジュールを使う）
- [x] 部品ごとの確認用プログラムを作る（`checks/`、platformio.ini の `check_○○` 環境。2026-11-26）
- [ ] 1つずつつないで確認し、結果と日付を記録する
- [ ] 赤外線：点灯 → 全灯 を続けて送る間隔（config.h の kIrCommandGapMs）が足りているか。自分が送った信号を受信してしまわないか
- [ ] 人感センサー：部屋の四隅で検知できるか、椅子で30分じっとしていても在室が続くか、ベッドで1時間横になったときに何回見失うか
- [ ] LD2410C：アプリで無人持続時間を60秒にし、調整後にBluetoothのパスワードを設定する（security.md）

## Phase 3 機能開発中

### 10 赤外線コード一覧（あると助かる）
`docs/ir-codes.md`　信号を取得するたびに追記する。

- [ ] 家電ごとにメーカーとリモコン型番を書く
- [ ] エアコンの規格を IRrecvDumpV2 で調べ、IRremoteESP8266が対応しているか確認する
- [ ] プロトコルを書く（NEC、家製協（AEHA）など）
- [ ] 照明のボタンごとの信号データを記録する
- [ ] 取得方法（シリアルモニタでの読み取り手順）を書く

### 10b 外部サービスの設定記録（後から追加）
`docs/cloud-setup.md`　コードの外にある設定を、作り直せるように残す。Sinric Proを設定するときに書く。

- [ ] Sinric Proに登録した機器の種類と名前（照明はLight、エアコン。人感センサーは登録しない）
- [ ] Alexaで呼ぶ名前と、AlexaアプリでSinric Proスキルを有効にする手順
- [ ] Alexaアプリで作った定型アクション（「常夜灯」→明るさ10%、「全灯」→明るさ100%）
- [ ] Sinric Proのローカル制御を無効にしたか（security.md）

### 11 設計判断メモ（簡易ADR）（あると助かる）
`docs/decisions.md`　「AとBで迷った」が起きたときだけ書く。

- [x] 書式を決める（日付／状態／選択肢／決定／理由／影響）
- [x] 最初の判断を書く（ADR-001 Alexa連携方式）
- [x] ADR-002 信号の取得方法、ADR-003 人感センサー、ADR-004 照度センサー

## Phase 4 仕上げ

### 12 動作確認チェックリスト（総合確認）（あると助かる）
`docs/test-checklist.md`（後半：総合確認）　改造するたびに同じ確認を繰り返せるようにする。前半の単体確認は09b。

- [ ] 音声で、すべての対象家電が反応するか
- [ ] 人感センサー：不在が続いたら照明が消えるか。じっと座っていても消えないか
- [ ] 照度センサー：暗いときだけ点くか。点灯と消灯を繰り返さないか
- [ ] 夜間：0時に点灯していたら常夜灯になるか。手動で消したあと、夜間に見失い・再検知があっても点かないか。7時に在室なら点くか
- [ ] 手動で消したあと、2人目が入ってきても点かないか
- [ ] 時刻が取れない状態（ネットを切って再起動）で、自動点灯しないか
- [ ] Wi-Fiが切れたあと自動で復帰するか
- [ ] 電源を入れ直しても正しく動くか

### 13 README（完成）
`README.md`、`README.en.md`　骨組みの中身を埋める。日本語と英語の両方を同じ内容に揃える。

- [ ] セットアップ手順を書き、実際にゼロからやり直して確かめる
- [ ] 使い方に実物の写真を入れる
- [ ] 各docsへのリンクを貼る

### 14 既知の問題・CHANGELOG（あると助かる）
`CHANGELOG.md`

- [ ] 今わかっている問題と回避策を書く
- [ ] v0.1.0としてここまでの変更を記録する

### 15 LICENSE（公開する場合）
`LICENSE`

- [ ] ライセンスを選んで置く（迷ったらMIT）
