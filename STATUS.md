# 出荷時の状態 · TV＋GamePad＋スマホ：秘密情報を分けた協力ゲーム

基準日: 2026-09-12。実機完成率のような根拠のない割合は使わない。

## 実装したもの

- 別トークンの3画面と秘密情報を配らない状態API
- 同一操作の再送拒否、ラウンド・協力勝敗ロジック
- Wii U向けソースとCの受信フォーマットテスト

## 未実装または未検証

- Wii U向けビルドとwiiu-curlリンク確認
- 実機TV/GamePad/スマホの同時起動
- 実機ネットワーク断・遅延・HOME復帰の検証

## 検証した環境

Linux / Node v22.16.0 / Python 3.13.5。ホストCがあるものはGCC/Clang、WASMはclangのwasm32を使用。ランタイム第三者パッケージは取得していない。devkitPro SDK、Wii U、GamePad、XD-Y4800、Text Loader、実LLMモデルはこの環境にはない。

Node/Python/ホストCの結果は`verification/`のログを参照。完全な集計は一括パッケージの`VERIFICATION.md`。各個別ZIPはテストを単独実行できる。

ブラウザE2Eは成功を確認していない。プロジェクト01〜04で実ブラウザを起動して試したが、ページ遷移が`net::ERR_BLOCKED_BY_ADMINISTRATOR`で拒否された。05/06/08では同じ制約があるためブラウザE2Eを繰り返さなかった。管理設定を迂回していない。したがってUI操作・WebRTC映像・モバイル動作を検証済みとは呼ばない。

## 続きの記録

Codexは出荷時ログを残したまま、ローカルの実行結果を`LOCAL_RESULTS.md`と`verification/local-*`へ追加する。失敗は原因別に記録し、未検証部分をチェックリストのチェックだけで完成にしない。

## 最終出荷テストの集計

| 層 | 件数 | 結果 |
|---|---:|---|
| node | 13 | PASS |
| host-c | 1実行ファイル | PASS |

`verification/cloud-summary.json`と各ログに記録。Cのassert数をNode/Pythonのテスト件数へ足していない。


## ローカル確認の追記（2026-09-12）

番号を外した独立リポジトリへ取り込み、既存のローカルテストを実行して合格。出荷時記録は維持した。詳細は[LOCAL_RESULTS.md](LOCAL_RESULTS.md)と[機械可読な結果](verification/local-summary.json)。ブラウザE2E・実機はNOT_RUN。


## 2026-09-13の実装

選択/確定を直列送信し、revisionとroundで古い応答・旧ラウンド操作を扱う。PCブラウザーの主要操作を確認。Wii Uターゲットビルド・実機起動はNOT_RUN。詳細はLOCAL_RESULTS.md。


## 今回の最終到達点（2026-09-13）

Node 20件PASS, ホストC 1件PASS。PCの内蔵ブラウザーで主要操作を確認済み。Wii U/GamePad/XD-Y4800を使った実機動作はNOT_RUN。詳細と最終ログはLOCAL_RESULTS.md。
