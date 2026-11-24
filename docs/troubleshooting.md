# ハマりログ

詰まったことと、どう解決したかの記録。同じ問題にまたぶつかったときに、ここを見れば済むようにする。
新しいものを上に追加する。

## 書き方

```
## #番号 日付 タイトル
- 症状：何が起きたか（エラーの文はそのまま貼る）
- 原因：なぜ起きたか（分からなければ「不明」）
- 解決：何をしたら直ったか
- 参考：見たページ、関連する書類
- 状態：解決 / 未解決 / 回避中
```

---

## #2 2026-11-24 pioarduinoの「stable」の中身がESP32 Arduino core 4.0.0に変わっていた
- 症状：`platform` を `…/releases/download/stable/…` にしていると、ESP32 Arduino core 4.0.0（pioarduino 61.04.00）が入る。使う予定のライブラリ（SinricPro、IRremoteESP8266）はcore 3.xまでしか対応を表明していない。
- 原因：「stable」は「その時点のおすすめ版」を指す目印で、2026-11-19にcore 4.0.0入りの版へ切り替わった。
- 解決：`platformio.ini` の `platform` を、バージョン番号入りのURL（55.03.313 = core 3.3.13）に固定した。
- 参考：[decisions.md](decisions.md) ADR-005、[development.md](development.md)
- 状態：回避中（ライブラリがcore 4に対応したら移行を検討する）

## #1 2026-11-24 VS Codeの画面下にビルド（✓）などのボタンが出ない
- 症状：pioarduino IDE と C/C++ の拡張機能を入れ、リポジトリのフォルダを開いても、画面下のバーにビルド・書き込みのボタンが出なかった。
- 原因：拡張機能を入れた直後で、pioarduinoが有効になっていなかった（VS Codeの再起動が必要だった）。
- 解決：VS Codeを閉じて開き直したら、ボタンが出た。
- 参考：[development.md](development.md) インストール手順3
- 状態：解決
