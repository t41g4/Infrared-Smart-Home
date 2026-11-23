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
| 05 | ピンアサイン表 | [docs/pins.md](docs/pins.md) | 作成済み（コードの定数名は実装時に合わせる） |
| 06 | 秘密情報の管理 | [include/secrets.h.example](include/secrets.h.example) | 完了（本物の secrets.h は各自のPCで作る） |
| 06b | 開発環境（後から追加） | [docs/development.md](docs/development.md) | 書類は作成済み。PCへのインストールと初回ビルドが残り ← 次はここ |
| 07 | README（骨組み） | README.md | 未着手 |
| 08 | TODO／Issue | GitHub Issues | 未着手 |
| 09 | ハマりログ | docs/troubleshooting.md | 未着手 |
| 10 | 赤外線コード一覧 | docs/ir-codes.md | 未着手 |
| 11 | 設計判断メモ（ADR） | [docs/decisions.md](docs/decisions.md) | 継続中（ADR-001〜004） |
| 12 | 動作確認チェックリスト | docs/test-checklist.md | 未着手 |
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
- [ ] コード内のピン定数名と表を一致させる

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
- [ ] PCにVS Code、Python、pioarduinoを入れ、インストール手順を実際の内容に合わせて直す
- [ ] platformio.ini を作り、空のプログラムでビルドと書き込みを確認する
- [ ] 動いたバージョンを development.md の記録表に書き、platformio.ini のバージョンを固定する

### 07 README（骨組み）
`README.md`　この時点では見出しだけでいい。中身は最後に埋める。

- [ ] 概要を1行で書く
- [ ] 見出しを用意する（必要なもの／セットアップ／使い方）

### 08 TODO／Issue
GitHub Issues　要件メモのMVPを作業単位に分ける。

- [ ] MVPの各項目をIssueに分解する
- [ ] ラベルを作る（feature / bug / docs）

### 09 ハマりログ（ここから継続）
`docs/troubleshooting.md`　ファイルだけ先に作っておき、詰まるたびに書き足す。

- [ ] テンプレートを用意する（症状／原因／解決／参考）
- [ ] 最初の1件を書く

## Phase 3 機能開発中

### 10 赤外線コード一覧（あると助かる）
`docs/ir-codes.md`　信号を取得するたびに追記する。

- [ ] 家電ごとにメーカーとリモコン型番を書く
- [ ] エアコンの規格を IRrecvDumpV2 で調べ、IRremoteESP8266が対応しているか確認する
- [ ] プロトコルを書く（NEC、家製協（AEHA）など）
- [ ] 照明のボタンごとの信号データを記録する
- [ ] 取得方法（シリアルモニタでの読み取り手順）を書く

### 11 設計判断メモ（簡易ADR）（あると助かる）
`docs/decisions.md`　「AとBで迷った」が起きたときだけ書く。

- [x] 書式を決める（日付／状態／選択肢／決定／理由／影響）
- [x] 最初の判断を書く（ADR-001 Alexa連携方式）
- [x] ADR-002 信号の取得方法、ADR-003 人感センサー、ADR-004 照度センサー

## Phase 4 仕上げ

### 12 動作確認チェックリスト（あると助かる）
`docs/test-checklist.md`　改造するたびに同じ確認を繰り返せるようにする。

- [ ] 音声で、すべての対象家電が反応するか
- [ ] 人感センサー：不在が続いたら照明が消えるか。じっと座っていても消えないか
- [ ] 照度センサー：暗いときだけ点くか。点灯と消灯を繰り返さないか
- [ ] Wi-Fiが切れたあと自動で復帰するか
- [ ] 電源を入れ直しても正しく動くか

### 13 README（完成）
`README.md`　骨組みの中身を埋める。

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
